// Copyright (c) 2022 Israel.
// All rights reserved to Tel Aviv University.
//
// SPDX-License-Identifier: GPL-3.0-or-later.
//
// Author(s) : Efi Fogel         <efifogel@gmail.com>
//             Michael Bilevich  <michaelmoshe@mail.tau.ac.il>

#define BOOST_BIND_GLOBAL_PLACEHOLDERS 1

#include <boost/python.hpp>
#include <boost/python/suite/indexing/vector_indexing_suite.hpp>
#include <boost/python/stl_iterator.hpp>
#include <boost/python/numpy.hpp>

#include "Mesh.hpp"
#include "marching_voxels.h"
#include "vbfdml.h"

namespace bp = boost::python;
namespace np = boost::python::numpy;


VoxelBuffer* init_voxel_buffer3(int n)
{
    VoxelBuffer* vb = new VoxelBuffer();
    vb->Init(n, 3);
    return vb;
}

void fill_incremental_voxel_buffer3(VoxelBuffer& vb)
{
    for (int i = 0; i < vb.pow; i++)
        vb.buffer[i] = i;
}

np::ndarray voxel_buffer3_to_numpy(const VoxelBuffer& vb)
{
    bp::list l;
    for (int i = 0; i < vb.pow; i++)
        l.append(vb.buffer[i]);
    np::ndarray arr = np::array(l);
    return arr.reshape(bp::make_tuple(vb.n, vb.n, vb.n));
}

BoxExtent* init_box_extent3(float width, float height, float depth, float dx, float dy, float dz)
{
    BoxExtent* be = new BoxExtent();
    be->Init(3);

    be->extent[0] = width;
    be->extent[1] = height;
    be->extent[2] = depth;
    be->offset[0] = dx;
    be->offset[1] = dy;
    be->offset[2] = dz;

    return be;
}

np::ndarray box_extent3_extent_to_numpy(const BoxExtent& be)
{
    bp::list l;
    l.append(be.extent[0]);
    l.append(be.extent[1]);
    l.append(be.extent[2]);
    np::ndarray arr = np::array(l);
    return arr;
}

np::ndarray box_extent3_offset_to_numpy(const BoxExtent& be)
{
    bp::list l;
    l.append(be.offset[0]);
    l.append(be.offset[1]);
    l.append(be.offset[2]);
    np::ndarray arr = np::array(l);
    return arr;
}

float2* init_float2_zero()
{
    return new float2();
}

float2* init_float2_values(float x, float y)
{
    return new float2(x, y);
}

Measurement* init_measurement(float dist, float rotation)
{
    Measurement* m = new Measurement();
    m->dist = dist;
    m->rotation = rotation;
    return m;
}

Prediction* init_prediction()
{
    return new Prediction();
}

Polygon2D* init_polygon()
{
    return new Polygon2D();
}

Polygon2D* init_polygon_from_points(bp::list vertices)
{
    Polygon2D* polygon = new Polygon2D();
    for (int i = 0; i < bp::len(vertices); i++)
        polygon->m_vertices.push_back(bp::extract<float2>(vertices[i]));
    return polygon;
}

bp::list polygon_get_vertices(const Polygon2D& polygon)
{
    bp::list vertices;
    for (auto v : polygon.m_vertices)
        vertices.append(v);
    return vertices;
}

VoxelBuffer* single_measurement(Polygon2D& polygon, Measurement& measurement, BoxExtent& extent, int n, bool useGPU = true)
{
    VoxelBuffer* res = new VoxelBuffer();
    res->Init(n, 3);
    SingleMeasurement(polygon, measurement, extent, n, *res, useGPU);
    return res;
}

VoxelBuffer* do_intersect(VoxelBuffer& m1, VoxelBuffer& m2, int n, bool useConv3D = true, bool useGPU = true)
{
    VoxelBuffer* res = new VoxelBuffer();
    res->Init(n, 3);
    DoIntersect(m1, m2, *res, n, useConv3D, useGPU);
    return res;
}

VoxelBuffer* polygon_filter(Polygon2D& polygon, BoxExtent& extent, VoxelBuffer& buffer)
{
    VoxelBuffer* res = new VoxelBuffer();
    res->Init(buffer.n, 3);
    // Copy the old buffer into the new one
    for (int i = 0; i < buffer.pow; i++)
        res->buffer[i] = buffer.buffer[i];
    PolygonFilter(polygon, extent, *res);
    return res;
}

bp::list predict(VoxelBuffer& buffer, BoxExtent& extent)
{
    std::vector<Prediction> predictions;
    Predict(buffer, extent, predictions);

    bp::list res;
    for (auto p : predictions)
        res.append(p);
    return res;
}

BOOST_PYTHON_MODULE(vbfdml) {
    Py_Initialize();
    np::initialize();

    bp::class_<VoxelBuffer>("VoxelBuffer3")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_voxel_buffer3))
        .def("to_numpy", voxel_buffer3_to_numpy)
        .def("fill_dummy_data", fill_incremental_voxel_buffer3)
        .def_readwrite("n", &VoxelBuffer::n)
    ;

    bp::class_<BoxExtent>("BoxExtent3")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_box_extent3))
        .def("extent_to_numpy", box_extent3_extent_to_numpy)
        .def("offset_to_numpy", box_extent3_offset_to_numpy)
    ;

    bp::class_<float2>("float2")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_float2_zero))
        .def("__init__", bp::make_constructor(&init_float2_values))
        .def_readwrite("x", &float2::x)
        .def_readwrite("y", &float2::y)
    ;

    bp::class_<Measurement>("Measurement")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_measurement))
        .def_readwrite("dist", &Measurement::dist)
        .def_readwrite("rotation", &Measurement::rotation)
    ;

    bp::class_<Prediction>("Prediction")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_prediction))
        .def_readwrite("x", &Prediction::x)
        .def_readwrite("y", &Prediction::y)
        .def_readwrite("theta", &Prediction::theta)
        .def_readwrite("cnt", &Prediction::cnt)
    ;

    bp::class_<Polygon2D>("Polygon2D")
        .def(bp::init<>())
        .def("__init__", bp::make_constructor(&init_polygon))
        .def("__init__", bp::make_constructor(&init_polygon_from_points))
        .def("get_vertices", polygon_get_vertices)
        .def("load_from_file", &Polygon2D::LoadFromFile)
    ;

    bp::def("single_measurement", single_measurement, bp::return_internal_reference<>());
    bp::def("do_intersect", do_intersect, bp::return_internal_reference<>());
    bp::def("polygon_filter", polygon_filter, bp::return_internal_reference<>());
    bp::def("predict", predict);
}
