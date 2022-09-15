#pragma once

#include "marching_voxels.h"

#include <vector>
#include <string>
#include <fstream>

struct float2
{
    float x, y;
    float2(float x = 0.f, float y = 0.f);
};

struct Polygon2D
{
    std::vector<float2> m_vertices;

    void LoadFromFile(std::string filename);
};

struct Measurement
{
    float dist = 1.f;
    float rotation = 0.f;
};

struct Prediction
{
    float x, y, theta;
    int cnt;
};

// Fills a voxel buffer with the sqrt(3)/n approximation of a single measurement set manifold
void SingleMeasurement(Polygon2D& polygon, Measurement& measurement, BoxExtent& extent, int n, VoxelBuffer& result, bool useGPU = true);
// Intersects two voxel buffers
void DoIntersect(VoxelBuffer& m1, VoxelBuffer& m2, VoxelBuffer& output, int n, bool useConv3D = true, bool useGPU = true);
// Filters voxels that lie outside a polygonal room
void PolygonFilter(Polygon2D& polygon, BoxExtent& extent, VoxelBuffer& buffer);
// Outputs predictions of center of mass of each component in the voxel buffer
void Predict(VoxelBuffer& buffer, BoxExtent& extent, std::vector<Prediction>& predictions);