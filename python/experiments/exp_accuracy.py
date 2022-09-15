import os
import time
import math
import tqdm
import vbfdml
import argparse
import pandas as pd
import matplotlib.pyplot as plt

from visualize import *
from polygon_utils import *
from utils import *

NUM_WALLS = 70
NUM_EXPERIMENTS = 100
AVG_RHO = 16

def error_upper_bound(n):
    return AVG_RHO * (3 ** 0.5) / n

def error_lower_bound(n):
    return 2 * (3 * AVG_RHO / (4 * math.pi)) ** (1/3) / n

def test_accuracy(n, pw=None, be=None):
    if pw is None:
        pw = generate_random_polygon(NUM_WALLS)
        be = vbfdml.BoxExtent3(
            2.2, 2.2 ,3.14159265 * 2,
            0.0, 0.0, 0.0
        )

    pt = sample_random_point(pw, be)
    q, dist, q_l2, dist_l2, cnt = verify_point(pw, be, pt, n)
    eps_thresh = error_upper_bound(n) * 3

    success = q and (dist <= eps_thresh)
    success_l2 = q_l2 and (dist_l2 <= eps_thresh)
    return success, dist, success_l2, dist_l2, cnt

if __name__ == "__main__":

    parser = argparse.ArgumentParser(description="accuracy and success rate experiment")
    parser.add_argument('--n', type=int, default=-1)
    parser.add_argument('--poly', type=str, default="random")
    args = parser.parse_args()

    pw = None
    be = None
    if args.poly == "random":
        pass
    elif args.poly == "lab":
        pw = PolygonWrapper()
        pw.from_file("../../resources/polygons/lab_refined4.poly")
        be = vbfdml.BoxExtent3(6.5, 5, 2 * math.pi, 0, 0, 0)
    elif args.poly == "floor-plan":
        pw = PolygonWrapper()
        pw.from_file("../../resources/polygons/checkpoint.poly")
        be = vbfdml.BoxExtent3(40, 20, 2 * math.pi, 2, 0, 0)



    d = {'workspace': [], 'n': [], 'success_rate': [], 'mean_error': [], 'success_rate_l2': [], 'mean_error_l2': [], 'num_preds': [], 'error_ub': [], 'error_lb': [], 'avg_time': []}

    # Ns = [50, 60, 70, 80, 90, 100, 120, 150, 170, 200]
    if args.n < 0:
        # Ns = range(50, 260, 20)
        Ns = [50, 60, 70, 80, 90, 100, 120, 150]#, 170, 200]
    else:
        Ns = [args.n]

    for n in Ns:
        print()
        print(n)
        success_rate = 0
        mean_error = 0
        success_rate_l2 = 0
        mean_error_l2 = 0
        t0 = time.time()
        pred_cnt = 0
        for _ in tqdm.tqdm(range(NUM_EXPERIMENTS)):
            success, dist, success_l2, dist_l2, cnt = test_accuracy(n, pw, be)
            if success:
                success_rate += 1
                mean_error += dist
            if success_l2:
                success_rate_l2 += 1
                mean_error_l2 += dist_l2
            pred_cnt += cnt
        t1 = time.time()

        d['workspace'].append(args.poly)
        d['n'].append(n)
        d['success_rate'].append(success_rate / NUM_EXPERIMENTS * 100)
        if success_rate > 0:
            d['mean_error'].append(mean_error / success_rate)
        else:
            d['mean_error'].append(-1)
        d['success_rate_l2'].append(success_rate_l2 / NUM_EXPERIMENTS * 100)
        if success_rate_l2 > 0:
            d['mean_error_l2'].append(mean_error_l2 / success_rate_l2)
        else:
            d['mean_error_l2'].append(-1)
        d['num_preds'].append(pred_cnt / NUM_EXPERIMENTS)
        d['error_ub'].append(error_upper_bound(n))
        d['error_lb'].append(error_lower_bound(n))
        d['avg_time'].append((t1-t0) / NUM_EXPERIMENTS)
    
    df = pd.DataFrame(d)
    out_file = "../../paper/experiments/exp_accuracy.xlsx"
    if os.path.isfile(out_file):
        old_df = pd.read_excel(out_file)
        df = pd.concat([old_df, df])
    df.to_excel(out_file, index=False)

    print("Done!")
