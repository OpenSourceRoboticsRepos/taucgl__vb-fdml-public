#pragma once

#include <string>
#include <vector>
#include <fstream>

#include <vbfdml.h>

// Encapsulates the shared data in the viewer app
// This structure is accessible from all viewports
struct ViewerData
{
    Polygon2D m_polygon;
    BoxExtent m_extent;
    int m_n;
    std::vector<Measurement> m_measurements;
    std::vector<VoxelBuffer> m_buffers;
    std::vector<Prediction> m_predictions;
    VoxelBuffer m_isect;
    bool m_bOverlapManifolds;
    int m_isectCnt;
};