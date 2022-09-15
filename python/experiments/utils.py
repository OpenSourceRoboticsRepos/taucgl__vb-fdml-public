import time
import tqdm
import vbfdml

from visualize import *
from polygon_utils import *

def run_vbfdml(pw: PolygonWrapper, ms: list[vbfdml.Measurement], be: vbfdml.BoxExtent3, n: int):
    """
    Run VBFDML for a given measurement list
    """
    vbs = []
    for m in ms:
        vb = vbfdml.single_measurement(pw.poly, m, be, n, True)
        vb = vbfdml.do_intersect(vb, vb, n, True, True) # Expand!
        vb = vbfdml.polygon_filter(pw.poly, be, vb)
        vbs.append(vb)
    
    vb_isect = vbs[0]
    for vb in vbs[1:]:
        vb_isect = vbfdml.do_intersect(vb_isect, vb, n, False, True)

    return vbfdml.predict(vb_isect, be)

def generate_rotation_measurements(pw: PolygonWrapper, pt: vbfdml.Prediction, k=3, inc=math.pi/2):
    """
    Given a single point, generates k distance measurements inside a polygon, with some increments
    """
    original_theta = pt.theta
    ms = []
    for _ in range(k):
        d = pw.distance_measurement(pt)
        if d is None:
            d = 0
        ms.append(vbfdml.Measurement(d, pt.theta - original_theta))
        pt.theta += inc
        if pt.theta > math.pi:
            pt.theta -= 2 * math.pi
    pt.theta = original_theta
    return ms

def pred_dist_2d(pred1, pred2, be):
    return ((pred1.x - pred2.x)**2 + (pred1.y - pred2.y)**2) ** 0.5

def pred_dist_3d(pred1, pred2, be):
    # Normalize to be
    extent = be.extent_to_numpy()
    return (((pred1.x - pred2.x)/extent[0])**2 + ((pred1.y - pred2.y)/extent[1])**2 + ((pred1.theta - pred2.theta)/extent[2])**2) ** 0.5

def verify_point(pw: PolygonWrapper, be: vbfdml.BoxExtent3, pt: vbfdml.Prediction, n: int) -> tuple[vbfdml.Prediction, float]:
    """
    Runs the virtual experiment of rotation in place in a room to get four distances,
    Then runs the VBFDML and compares the results. Returns the closest (in L2, to the original) prediction point
    """
    ms = generate_rotation_measurements(pw, pt, k=6, inc=math.pi/4)
    preds = run_vbfdml(pw, ms, be, n)
    best_pred = None
    min_dist = None
    best_pred_l2 = None
    min_dist_l2 = None
    pred_cnt = 0

    be_diam = sum(be.extent_to_numpy() ** 2) ** 0.5

    for pred in preds:
        dist = pred_dist_3d(pt, pred, be)
        if min_dist_l2 is None or dist < min_dist_l2:
            min_dist_l2 = dist
            best_pred_l2 = pred

        ms_ = generate_rotation_measurements(pw, pred, k=6, inc=math.pi/4)
        dist = 0
        for i in range(6):
            dist += (ms[i].dist - ms_[i].dist) ** 2
        
        # if dist < 0.5 * be_diam:
        if True:
            if min_dist is None or dist < min_dist:
                min_dist = dist
                best_pred = pred
            pred_cnt += 1
    if best_pred:
        min_dist = pred_dist_3d(pt, best_pred, be)
    return best_pred, min_dist, best_pred_l2, min_dist_l2, pred_cnt
