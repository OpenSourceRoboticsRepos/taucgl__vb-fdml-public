#include "marching_voxels.h"

#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <cassert>

// VoxelBuffer::~VoxelBuffer()
// {
//     if (this->buffer) delete[] buffer;
// }

void VoxelBuffer::Init(int n, int d)
{
    int pow = 1;
    for (int i = 0; i < d; i++)
        pow *= n;
    buffer = new float[pow];
    this->n = n;
    this->d = d;
    this->pow = pow;
}
void VoxelBuffer::Delete()
{
    if (buffer) delete[] buffer;
}
void VoxelBuffer::ExportOBJ(const char* path, BoxExtent& be)
{
    std::ofstream fp(path);

    int cnt = 0;
    // Export OBJ vertices
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
            {
                // std::cout << buffer[i + j * n + k * n * n] << std::endl;
                if (buffer[i + j * n + k * n * n] <= 0)
                    continue;
                float x = (0.5 - (float)i/(float)(n-1)) * be.extent[0];
                float y = (0.5 - (float)j/(float)(n-1)) * be.extent[1];
                float z = (0.5 - (float)k/(float)(n-1)) * be.extent[2];
                fp << "v " << x << " " << y << " " << z << std::endl;
                cnt ++;
            }
    // Export each point as a separate (degenerate) face
    // std::cout << "Num points: " << cnt << std::endl;
    for (int f = 0; f < cnt; f++)
        fp << "f " << (f+1) << " " << (f+1) << " " << (f+1) << std::endl;
    fp.close();
}

void BoxExtent::Init(int d)
{
    extent = new float[d];
    offset = new float[d];
}
void BoxExtent::Delete()
{
    if (extent) delete[] extent;
    if (offset) delete[] offset;
}

void MarchingVoxels(const char* mv_cl_str, const char* imp_f_str, BoxExtent& extent, VoxelBuffer& output, bool useGPU)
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

    // Generate extent buffer
    cl_mem extentBuffer = clCreateBuffer(context, CL_MEM_READ_ONLY, output.d * sizeof(float), NULL, &ret);
    ret = clEnqueueWriteBuffer(commandQueue, extentBuffer, CL_TRUE, 0, output.d * sizeof(float), (void*)extent.extent, 0, NULL, NULL);

    // Generate offset buffer
    cl_mem offsetBuffer = clCreateBuffer(context, CL_MEM_READ_ONLY, output.d * sizeof(float), NULL, &ret);
    ret = clEnqueueWriteBuffer(commandQueue, offsetBuffer, CL_TRUE, 0, output.d * sizeof(float), (void*)extent.offset, 0, NULL, NULL);

    // Get information
    size_t maxWgSize;
    clGetDeviceInfo(device, CL_DEVICE_MAX_WORK_GROUP_SIZE, sizeof(size_t), &maxWgSize, NULL);
    // std::cout << "Maximum workgroup size: " << maxWgSize << std::endl;

    //////////////////
    // OpenCL Program
    //////////////////
    // For marching voxels we also need to compute (hopefully once) 2^d
    int pow_2_d = 1;
    for (int i = 0; i < output.d; i++)
        pow_2_d *= 2;

    std::string opencl_script;

    opencl_script += "#define CONST_D " + std::to_string(output.d) + "\n";
    opencl_script += "#define CONST_2_D " + std::to_string(pow_2_d) + "\n";
    opencl_script += "#define CONST_N " + std::to_string(output.n) + "\n\n";
    opencl_script += mv_cl_str;
    opencl_script += "\n";
    opencl_script += imp_f_str;

    const char* opencl_script_cstr = opencl_script.c_str();

    cl_program program = clCreateProgramWithSource(context, 1, (const char**)&opencl_script_cstr, NULL, &ret);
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
        localws[i] = (size_t)WORKGROUP_SIZE;
        globalws[i] = (size_t)output.n;
    }

    // Step 1: Compute the implicit function in a grid
    VoxelBuffer tmpGrid;
    tmpGrid.Init(output.n, output.d);
    cl_mem tmpBuffer = clCreateBuffer(context, CL_MEM_READ_WRITE, tmpGrid.pow * sizeof(float), NULL, &ret);

    cl_kernel compute_imp_f_grid = clCreateKernel(program, "compute_imp_f_grid", &ret);
    clSetKernelArg(compute_imp_f_grid, 0, sizeof(cl_mem), (void*)&extentBuffer);
    clSetKernelArg(compute_imp_f_grid, 1, sizeof(cl_mem), (void*)&offsetBuffer);
    clSetKernelArg(compute_imp_f_grid, 2, sizeof(cl_mem), (void*)&tmpBuffer);
    ret = clEnqueueNDRangeKernel(commandQueue, compute_imp_f_grid, output.d, NULL, globalws, localws, 0, NULL, NULL);
    ret = clEnqueueReadBuffer(commandQueue, tmpBuffer, CL_TRUE, 0, tmpGrid.pow * sizeof(float), (void*)tmpGrid.buffer, 0, NULL, NULL);

    // Step 2: Use the temporary grid to find the boundary of the implicit manifold
    cl_kernel marching_voxels = clCreateKernel(program, "marching_voxels", &ret);
    clSetKernelArg(marching_voxels, 0, sizeof(cl_mem), (void*)&tmpBuffer);
    clSetKernelArg(marching_voxels, 1, sizeof(cl_mem), (void*)&outputBuffer);
    ret = clEnqueueNDRangeKernel(commandQueue, marching_voxels, output.d, NULL, globalws, localws, 0, NULL, NULL);
    // std::cerr << ret << std::endl;
    assert(ret == CL_SUCCESS);

    ret = clEnqueueReadBuffer(commandQueue, outputBuffer, CL_TRUE, 0, output.pow * sizeof(float), (void*)output.buffer, 0, NULL, NULL);
    assert(ret == CL_SUCCESS);

    clFlush(commandQueue);
    clFinish(commandQueue);
    clReleaseKernel(compute_imp_f_grid);
    clReleaseKernel(marching_voxels);
    clReleaseProgram(program);
    clReleaseMemObject(outputBuffer);
    clReleaseMemObject(extentBuffer);
    clReleaseMemObject(offsetBuffer);
    clReleaseMemObject(tmpBuffer);
    clReleaseCommandQueue(commandQueue);
    clReleaseContext(context);
}
