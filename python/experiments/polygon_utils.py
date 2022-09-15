import math
import math
import random

import vbfdml
import CGALPY

Ker = CGALPY.Ker
FT = Ker.FT
Point_2 = Ker.Point_2
Segment_2 = Ker.Segment_2
Ray_2 = Ker.Ray_2
Vector_2 = Ker.Vector_2

Aos2 = CGALPY.Aos2
Arrangement_2 = Aos2.Arrangement_2
Curve_2 = Aos2.Geometry_traits_2.Curve_2
TPoint = Aos2.Geometry_traits_2.Point_2
Arr_trapezoid_ric_point_location = Aos2.Arr_trapezoid_ric_point_location

Vertex = Arrangement_2.Vertex
Halfedge = Arrangement_2.Halfedge
Face = Arrangement_2.Face

class PolygonWrapper(object):
    def __init__(self):
        self.poly = None
        self.arr = None
        self.pl = None
        self.walls = []

    def from_file(self, path):
        poly = vbfdml.Polygon2D()
        poly.load_from_file(path)
        self.set_polygon(poly)
    
    def set_polygon(self, poly: vbfdml.Polygon2D):
        """
        Set and build auxillary data structures for a given vbfdml Polygon2D
        """
        self.poly = poly
        
        # Build arrangement out of polygon
        self.arr = Arrangement_2()
        points = []
        for v in self.poly.get_vertices():
            points.append(Point_2(FT(v.x), FT(v.y)))
        self.walls = []
        for i in range(len(points)-1):
            i_ = (i+1) % len(points)
            self.walls.append(Segment_2(points[i], points[i_]))
        Aos2.insert(self.arr, [Curve_2(seg) for seg in self.walls])

        # Build point location
        self.pl = Arr_trapezoid_ric_point_location(self.arr)

    def contains(self, pt: vbfdml.float2):
        """
        Gets a float2 and returns True if it is located inside the room
        """
        query = TPoint(FT(pt.x), FT(pt.y))
        # f = Face()
        obj = self.pl.locate(query)
        if type(obj) is Face and not obj.is_unbounded():
            return True
        return False

    def distance_measurement(self, pred: vbfdml.Prediction):
        """
        Runs a ray intersection from a given location prediction
        """
        p = Point_2(FT(pred.x), FT(pred.y))
        v = Vector_2(FT(math.cos(pred.theta)), FT(math.sin(pred.theta)))
        ray = Ray_2(p, v)

        min_dist = None
        for wall in self.walls:
            obj = Ker.intersection(ray, wall)
            if obj is None or type(obj) != Point_2:
                continue
            q = obj

            dist = (p.x() - q.x()) * (p.x() - q.x()) + (p.y() - q.y()) * (p.y() - q.y())
            if min_dist is None or dist < min_dist:
                min_dist = dist
        
        if min_dist is not None:
            min_dist = min_dist.to_double() ** 0.5
        return min_dist




def sample_random_point(pw: PolygonWrapper, be: vbfdml.BoxExtent3) -> vbfdml.Prediction:
    """
    Sample uniformly a random point inside the polygon
    """
    be_offset = be.offset_to_numpy()
    be_extent = be.extent_to_numpy() * 0.5

    x = random.uniform(be_offset[0] - be_extent[0], be_offset[0] + be_extent[0])
    y = random.uniform(be_offset[1] - be_extent[1], be_offset[1] + be_extent[1])
    theta = random.uniform(be_offset[2] - be_extent[2], be_offset[2] + be_extent[2])

    if pw.contains(vbfdml.float2(x, y)):
        res = vbfdml.Prediction()
        res.x = x
        res.y = y
        res.theta = theta
        res.cnt = -1
        return res
    return sample_random_point(pw, be)


    
def generate_random_polygon(n, angle_err=0.1, radius_err=0.2, radius_mean=1.0) -> PolygonWrapper:
    """
    Creates a random (simple) polygon
    Adapted from: https://stackoverflow.com/questions/8997099/algorithm-to-generate-random-2d-polygon
    """
    # Generate angles (with errors), where the mean in 2pi/n
    angles = []
    for _ in range(n):
        angle = random.uniform(2*math.pi / n - angle_err, 2 * math.pi / n + angle_err)
        angles.append(angle)
    
    # Normalize angles so that their sum is 2pi
    sum_angles = sum(angles)
    for i in range(n):
        angles[i] = angles[i] * 2 * math.pi / sum_angles 
    
    # Generate the points
    points = []
    theta = 0
    for i in range(n):
        theta += angles[i]
        radius = random.gauss(radius_mean, radius_err)
        if radius > 2 * radius_mean:
            radius = 2 * radius_mean
        points.append(vbfdml.float2(radius * math.cos(theta), radius * math.sin(theta)))
    points.append(points[0])

    poly = vbfdml.Polygon2D(points)
    res = PolygonWrapper()
    res.set_polygon(poly)

    return res
    
