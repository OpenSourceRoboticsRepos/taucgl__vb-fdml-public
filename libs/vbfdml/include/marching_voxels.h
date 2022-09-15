#pragma once

#define WORKGROUP_SIZE 1

struct BoxExtent;
struct VoxelBuffer;


// A n^d voxel grid buffer
struct VoxelBuffer
{
public:
    // ~VoxelBuffer();
    
    // Creates a n^d voxel grid buffer 
    void Init(int n, int d);
    // Deletes the given buffer
    void Delete();
    // Exports an *.OBJ point cloud
    void ExportOBJ(const char* path, BoxExtent& be);

    float* buffer = nullptr;
    int n, d, pow;
};

// Represents the box extent for which we compute the marching voxels algorithm
struct BoxExtent
{
public:
    // Creates a d-vector of box extent
    void Init(int d);
    // Delete the given box extent
    void Delete(); 

    float* extent = nullptr;
    float* offset = nullptr;
};

// Get an implicit function (as an OpenCL C code string) named "imp_f" and update the
// marching cubes buffer (in a given box extent)
// First argument is path to OpenCL kernel for the marching voxels program
void MarchingVoxels(const char* mv_cl_str, const char* imp_f_str, BoxExtent& extent, VoxelBuffer& output, bool useGPU = true);