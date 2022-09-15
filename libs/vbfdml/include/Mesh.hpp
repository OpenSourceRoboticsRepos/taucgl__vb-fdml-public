// Copyright (c) 2022 Israel.
// All rights reserved to Tel Aviv University.
//
// SPDX-License-Identifier: GPL-3.0-or-later.
//
// Author(s) : Efi Fogel         <efifogel@gmail.com>

#ifndef VBFDML_MESH_HPP
#define VBFDML_MESH_HPP

#include <array>
#include <vector>

namespace vbfdml {

typedef std::array<double, 3>                                   Point;
typedef std::array<double, 3>                                   Color;
typedef std::array<double, 3>                                   Normal;
typedef std::vector<size_t>                                     Polygon;

struct Mesh {
  /*! Construct default.
   */
  Mesh();

  /*! Construct a mesh and reserve space for the points and polygons.
   */
  Mesh(size_t num_points, size_t num_polygons, bool with_normals = false);

  /*! Construct a mesh from points and triangles.
   */
  Mesh(const std::vector<Point>& points, const std::vector<Polygon>& polygons);

  /*! Destruct.
   */
  ~Mesh();

  /*! Clear the mesh.
   */
  void clear();

  std::vector<Point> m_points;
  std::vector<Normal> m_normals;
  std::vector<Polygon> m_tris;
};

//! \brief constructs default.
inline Mesh::Mesh() {}

//! \brief constructs and reserve space.
inline Mesh::Mesh(size_t num_points, size_t num_tris, bool with_normals) {
  m_points.reserve(num_points);
  m_tris.reserve(num_tris);
  if (with_normals) m_normals.reserve(num_points);
}

//! \brief constructs a mesh from points and triangles.
inline Mesh::Mesh(const std::vector<Point>& points,
                  const std::vector<Polygon>& tris) :
  m_points(points),
  m_tris(tris)
{}

//! \brief destructs.
inline Mesh::~Mesh() { clear(); }

//! \brief clears the mesh.
inline void Mesh::clear() {
  m_points.clear();
  m_normals.clear();
  m_tris.clear();
}

}
#endif
