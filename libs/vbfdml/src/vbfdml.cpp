#include "vbfdml.h"
#include "vbfdml_kernels.h"

#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

#include <string>
#include <sstream>
#include <fstream>
#include <iostream>

#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Arr_non_caching_segment_traits_2.h>
#include <CGAL/Arrangement_2.h>
#include <CGAL/Arr_trapezoid_ric_point_location.h>
#include <CGAL/intersections.h>
typedef CGAL::Exact_predicates_inexact_constructions_kernel Kernel;
typedef Kernel::FT                                          Number_type;
typedef CGAL::Arr_non_caching_segment_traits_2<Kernel>      Traits;
typedef Traits::Point_2                                     Point;
typedef Traits::X_monotone_curve_2                          Segment;
typedef CGAL::Arrangement_2<Traits>                         Arrangement;
typedef Arrangement::Vertex_handle                          Vertex_handle;
typedef Arrangement::Halfedge_handle                        Halfedge_handle;
typedef Arrangement::Face_const_handle                      Face_handle;
typedef CGAL::Arr_trapezoid_ric_point_location<Arrangement> PL;

float2::float2(float x, float y)
{
    this->x = x;
    this->y = y;
}

void Polygon2D::LoadFromFile(std::string filename)
{
    m_vertices.clear();
    std::ifstream in(filename);
    while (in.good()) 
    {
        float x, y;
        in >> x >> y;
        float2 p(x, y);
        m_vertices.push_back(p);
    }
    m_vertices.push_back(m_vertices[0]);
}

void SingleMeasurement(Polygon2D& polygon, Measurement& measurement, BoxExtent& extent, int n, VoxelBuffer& result, bool useGPU)
{
    // Generate the implicit function preamble
    std::string imp_f_macro;
    imp_f_macro += "#define POLYGON_DEFINITION do {";
    for (int i = 0; i < polygon.m_vertices.size(); ++i)
    {  
        float2 p = polygon.m_vertices[i];
        imp_f_macro += "polygon[" + std::to_string(i) + "] = (float2){";
        imp_f_macro += std::to_string(p.x) + ", " + std::to_string(p.y) + "};";
    }
    imp_f_macro += "} while(0)\n";
    imp_f_macro += "#define POLYGON_N " + std::to_string(polygon.m_vertices.size()) + "\n";
    imp_f_macro += "#define M_ALPHA " + std::to_string(measurement.rotation) + "\n";
    imp_f_macro += "#define M_D " + std::to_string(measurement.dist) + "\n";
    
    std::string imp_f_str_with_macro = imp_f_macro + imp_f_str;

    MarchingVoxels(mv_cl_str, imp_f_str_with_macro.c_str(), extent, result, useGPU);
    // result.ExportOBJ("test.obj", extent);
}

void DoIntersect(VoxelBuffer& m1, VoxelBuffer& m2, VoxelBuffer& output, int n, bool useConv3D, bool useGPU)
{
    /////////////////
    // Init OpenCL
    /////////////////
    cl_int ret;

    cl_platform_id platform;
    ret = clGetPlatformIDs(1, &platform, NULL);

    cl_device_type deviceType = CL_DEVICE_TYPE_CPU;
    if (useGPU)
        deviceType = CL_DEVICE_TYPE_GPU;
    cl_device_id device;
    ret = clGetDeviceIDs(platform, deviceType, 1, &device, NULL);

    cl_context_properties cps[3] = {
        CL_CONTEXT_PLATFORM, (cl_context_properties)platform, 0
    };
    cl_context context = clCreateContext(cps, 1, &device, NULL, NULL, &ret);
    cl_command_queue commandQueue = clCreateCommandQueue(context, device, 0, &ret);

    // Generate output buffer
    cl_mem outputBuffer = clCreateBuffer(context, CL_MEM_WRITE_ONLY, output.pow * sizeof(float), NULL, &ret);

    // Generate manifold buffers
    cl_mem m1Buffer = clCreateBuffer(context, CL_MEM_READ_ONLY, m1.pow * sizeof(float), NULL, &ret);
    ret = clEnqueueWriteBuffer(commandQueue, m1Buffer, CL_TRUE, 0, m1.pow * sizeof(float), (void*)m1.buffer, 0, NULL, NULL);
    cl_mem m2Buffer = clCreateBuffer(context, CL_MEM_READ_ONLY, m2.pow * sizeof(float), NULL, &ret);
    ret = clEnqueueWriteBuffer(commandQueue, m2Buffer, CL_TRUE, 0, m2.pow * sizeof(float), (void*)m2.buffer, 0, NULL, NULL);

    // Generate conv3d buffers
    cl_mem m1ConvBuffer = clCreateBuffer(context, CL_MEM_READ_WRITE, m1.pow * sizeof(float), NULL, &ret);
    cl_mem m2ConvBuffer = clCreateBuffer(context, CL_MEM_READ_WRITE, m2.pow * sizeof(float), NULL, &ret);

    // Get information
    size_t maxWgSize;
    clGetDeviceInfo(device, CL_DEVICE_MAX_WORK_GROUP_SIZE, sizeof(size_t), &maxWgSize, NULL);
    // std::cout << "Maximum workgroup size: " << maxWgSize << std::endl;

    //////////////////
    // OpenCL Program
    //////////////////

    std::string isect_with_macro = std::string("#define CONST_N ") + std::to_string(n) + std::string("\n") + std::string(isect3d_str);
    const char* isect_cstr = isect_with_macro.c_str();

    cl_program program = clCreateProgramWithSource(context, 1, (const char**)&isect_cstr, NULL, &ret);
    ret = clBuildProgram(program, 0, NULL, NULL, NULL, NULL);

    char log[2048];
    ret = clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, 2048, (void*)log, NULL);
    // std::cout << log << std::endl;
    // std::cout << opencl_script_cstr << std::endl;

    //////////////////
    // OpenCL Kernels
    //////////////////

    size_t* localws = new size_t[output.d];
    size_t* globalws = new size_t[output.d];
    for (int i = 0; i < output.d; i++)
    {
        localws[i] = (size_t)1;
        globalws[i] = (size_t)output.n;
    }

    // Step 1: Compute 3D convolution for both manifolds
    cl_kernel conv3d = clCreateKernel(program, "conv3d", &ret);

    clSetKernelArg(conv3d, 0, sizeof(cl_mem), (void*)&m1Buffer);
    clSetKernelArg(conv3d, 1, sizeof(cl_mem), (void*)&m1ConvBuffer);
    ret = clEnqueueNDRangeKernel(commandQueue, conv3d, output.d, NULL, globalws, localws, 0, NULL, NULL);
    assert(ret == CL_SUCCESS);

    clSetKernelArg(conv3d, 0, sizeof(cl_mem), (void*)&m2Buffer);
    clSetKernelArg(conv3d, 1, sizeof(cl_mem), (void*)&m2ConvBuffer);
    ret = clEnqueueNDRangeKernel(commandQueue, conv3d, output.d, NULL, globalws, localws, 0, NULL, NULL);
    assert(ret == CL_SUCCESS);

    // Step 2: Intersect
    cl_kernel do_intersect = clCreateKernel(program, "do_intersect", &ret);
    if (useConv3D)
    {
        clSetKernelArg(do_intersect, 0, sizeof(cl_mem), (void*)&m1ConvBuffer);
        clSetKernelArg(do_intersect, 1, sizeof(cl_mem), (void*)&m2ConvBuffer);
    }
    else
    {
        clSetKernelArg(do_intersect, 0, sizeof(cl_mem), (void*)&m1Buffer);
        clSetKernelArg(do_intersect, 1, sizeof(cl_mem), (void*)&m2Buffer);
    }
    clSetKernelArg(do_intersect, 2, sizeof(cl_mem), (void*)&outputBuffer);
    ret = clEnqueueNDRangeKernel(commandQueue, do_intersect, output.d, NULL, globalws, localws, 0, NULL, NULL);
    assert(ret == CL_SUCCESS);
    ret = clEnqueueReadBuffer(commandQueue, outputBuffer, CL_TRUE, 0, output.pow * sizeof(float), (void*)output.buffer, 0, NULL, NULL);
    assert(ret == CL_SUCCESS);

    clFlush(commandQueue);
    clFinish(commandQueue);
    clReleaseKernel(conv3d);
    clReleaseKernel(do_intersect);
    clReleaseProgram(program);
    clReleaseMemObject(outputBuffer);
    clReleaseMemObject(m1Buffer);
    clReleaseMemObject(m2Buffer);
    clReleaseMemObject(m1ConvBuffer);
    clReleaseMemObject(m2ConvBuffer);
    clReleaseCommandQueue(commandQueue);
    clReleaseContext(context);
}

void PolygonFilter(Polygon2D& polygon, BoxExtent& extent, VoxelBuffer& buffer)
{
    // Convert polygon to arrangement
    std::vector<Segment> edges;
    for (int i = 0; i < polygon.m_vertices.size() - 1; i++)
    {
        Point p(polygon.m_vertices[i].x, polygon.m_vertices[i].y);
        Point q(
            polygon.m_vertices[(i+1) % polygon.m_vertices.size()].x, 
            polygon.m_vertices[(i+1) % polygon.m_vertices.size()].y);
        // std::cout << p << q << std::endl;
        edges.push_back(Segment(p, q));
    }
    Arrangement arr;
    CGAL::insert(arr, edges.begin(), edges.end());
    PL pl(arr);

    std::vector<Point> points;
    for (int i = 0; i < buffer.n; i++)
        for (int j = 0; j < buffer.n; j++)
        {
            float x = ((float)(i)/(float)(buffer.n-1) - 0.5f) * extent.extent[0] + extent.offset[0];
            float y = ((float)(j)/(float)(buffer.n-1) - 0.5f) * extent.extent[1] + extent.offset[1];

            // std::cout << x << " " << y << std::endl;

            typename CGAL::Arr_point_location_result<Arrangement>::Type obj = pl.locate(Point(x, y));
            const Face_handle* f;
            if ((f = boost::get<Face_handle>(&obj)) && ((*f)->is_unbounded()))
            {
                for(int k = 0; k < buffer.n; k++)
                {
                    for (int l1 = -1; l1 <= 1; l1++)
                    for (int l2 = -1; l2 <= 1; l2++)
                    for (int l3 = -1; l3 <= 1; l3++)
                    {
                        if (i + l1 < 0 || i + l1 >= buffer.n) continue;
                        if (j + l2 < 0 || j + l2 >= buffer.n) continue;
                        buffer.buffer[i+l1 + (j+l2) * buffer.n + k * buffer.n * buffer.n] = 0.f;
                    }
                }
            }
        }
}

// void _predict_dfs(VoxelBuffer& buffer, VoxelBuffer& visited, BoxExtent& extent, int i, int j, int k, Prediction& prediction)
// {
//     if (i <= 0 || i >= buffer.n) return;
//     if (j <= 0 || j >= buffer.n) return;
//     if (k <= 0 || k >= buffer.n) return;

//     for (int dx = -1; dx <= 1; dx++)
//     for (int dy = -1; dy <= 1; dy++)
//     for (int dz = -1; dz <= 1; dz++)
//     {
//         int idx = (i+dx) + (j+dy) * buffer.n + (k+dz) * buffer.n * buffer.n;
//         if (idx < 0 || idx >= buffer.pow) continue;
//         if (buffer.buffer[idx] < 0.5f) continue;
//         if (visited.buffer[idx] > 999.f) continue;

//         // Mark the node as visited
//         visited.buffer[idx] = 1000.f;

//         prediction.x += (-0.5f + (float)(i+dx)/(float)(buffer.n-1)) * extent.extent[0] + extent.offset[0];
//         prediction.y += (-0.5f + (float)(j+dy)/(float)(buffer.n-1)) * extent.extent[1] + extent.offset[1];
//         prediction.theta += (-0.5f + (float)(k+dz)/(float)(buffer.n-1)) * extent.extent[2] + extent.offset[2];
//         prediction.cnt++;

//         _predict_dfs(buffer, visited, extent, i+dx, j+dy, k+dz, prediction);
//     }
// }

// void Predict(VoxelBuffer& buffer, BoxExtent& extent, std::vector<Prediction>& predictions)
// {
//     VoxelBuffer visited;
//     visited.Init(buffer.n, buffer.d);
    
//     for (int idx = 0; idx < buffer.pow; idx++)
//         visited.buffer[idx] = buffer.buffer[idx];

    
//     for (int i = 1; i < buffer.n-1; i++)
//     for (int j = 1; j < buffer.n-1; j++)
//     for (int k = 1; k < buffer.n-1; k++)
//     {   
//         int idx = i + j * buffer.n + k * buffer.n * buffer.n;
//         if (buffer.buffer[idx] < 0.5f) continue;
//         if (visited.buffer[idx] > 999.f) continue;
        
//         Prediction prediction;
//         prediction.x = (-0.5f + (float)(i)/(float)(buffer.n-1)) * extent.extent[0] + extent.offset[0];
//         prediction.y = (-0.5f + (float)(j)/(float)(buffer.n-1)) * extent.extent[1] + extent.offset[1];
//         prediction.theta = (-0.5f + (float)(k)/(float)(buffer.n-1)) * extent.extent[2] + extent.offset[2];
//         prediction.cnt = 1;
        
//         // Mark the node as visited
//         visited.buffer[idx] = 1000.f;
        
//         _predict_dfs(buffer, visited, extent, i, j, k, prediction);
        
//         prediction.x /= (float)prediction.cnt;
//         prediction.y /= (float)prediction.cnt;
//         prediction.theta /= (float)prediction.cnt;
    
//         predictions.push_back(prediction);
//     }
    
// }


// Run DFS recursively on prediction voxels
void _predict_dfs(VoxelBuffer& buffer, VoxelBuffer& visited, BoxExtent& extent, int i, int j, int k, Prediction& prediction, int depth)
{
    if (depth > 800) return;
    for (int dx = -1; dx <= 1; dx++)
    for (int dy = -1; dy <= 1; dy++)
    for (int dz = -1; dz <= 1; dz++)
    {
        // Check if (i+dx,j+dy,k+dz) is a valid voxel
        if (((i+dx) < 0) || ((i+dx) >= buffer.n)) continue;
        if (((j+dy) < 0) || ((j+dy) >= buffer.n)) continue;
        if (((k+dz) < 0) || ((k+dz) >= buffer.n)) continue;

        int new_idx = (i+dx) + (j+dy) * buffer.n + (k+dz) * buffer.n * buffer.n;

        // Skip visited/empty voxels
        if (buffer.buffer[new_idx] < 0.5f) continue;
        if (visited.buffer[new_idx] > 999.f) continue;

        // Update prediction center
        prediction.x += (-0.5f + (float)(i+dx)/(float)(buffer.n-1)) * extent.extent[0] + extent.offset[0];
        prediction.y += (-0.5f + (float)(j+dy)/(float)(buffer.n-1)) * extent.extent[1] + extent.offset[1];
        prediction.theta += (-0.5f + (float)(k+dz)/(float)(buffer.n-1)) * extent.extent[2] + extent.offset[2];
        prediction.cnt += 1;

        // Mark as visited
        visited.buffer[new_idx] = 1000.f;
        // Recurse
        _predict_dfs(buffer, visited, extent, i+dx, j+dy, k+dz, prediction, depth+1);
    }
}

void Predict(VoxelBuffer& buffer, BoxExtent& extent, std::vector<Prediction>& predictions)
{
    // Store positive (large) value for visited voxels
    VoxelBuffer visited;
    visited.Init(buffer.n, buffer.d);

    for (int i = 0; i < buffer.n; i++)
    for (int j = 0; j < buffer.n; j++)
    for (int k = 0; k < buffer.n; k++)
    {
        int idx = i + j * buffer.n + k * buffer.n * buffer.n;
        
        // Skip visited/empty voxels
        if (buffer.buffer[idx] < 0.5f) continue;
        if (visited.buffer[idx] > 999.f) continue;

        // Set the prediction center (temporarily) at the current voxel
        Prediction prediction;
        prediction.x = (-0.5f + (float)(i)/(float)(buffer.n-1)) * extent.extent[0] + extent.offset[0];
        prediction.y = (-0.5f + (float)(j)/(float)(buffer.n-1)) * extent.extent[1] + extent.offset[1];
        prediction.theta = (-0.5f + (float)(k)/(float)(buffer.n-1)) * extent.extent[2] + extent.offset[2];
        prediction.cnt = 1;

        // Mark voxel as visited
        visited.buffer[idx] = 1000.f;

        _predict_dfs(buffer, visited, extent, i, j, k, prediction, 0);
        prediction.x /= (float)prediction.cnt;
        prediction.y /= (float)prediction.cnt;
        prediction.theta /= (float)prediction.cnt;

        predictions.push_back(prediction);
    }
}