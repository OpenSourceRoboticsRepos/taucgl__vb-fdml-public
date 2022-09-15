import time
import tqdm
import vbfdml
import pandas as pd
import matplotlib.pyplot as plt

from visualize import *
from polygon_utils import *
from utils import *

NUM_EXPERIMENTS = 10

def get_rho_list(n, conv, k):
    """
    Run a single experiment (with given n), get predictions and return a list of rhos
    If conv is true then apply Conv3D before voxel intersection
    """
    pw = generate_random_polygon(40)
    # pw = PolygonWrapper()
    # pw.from_file("resources/polygons/lab.poly")
    be = vbfdml.BoxExtent3(
        2.2, 2.2 ,3.14159265 * 2,
        0.0, 0.0, 0.0
    )
    pt = sample_random_point(pw, be)
    ms = generate_rotation_measurements(pw, pt, k=k)
    preds = run_vbfdml(pw, ms, be, n)
    # print("rho list done!")
    return [pred.cnt for pred in preds]


if __name__ == "__main__":
    d = {'n': [], 'k': [], 'avg_rho': []}

    for n in [10,50,100, 200]:
        for k in [3,4,5]:
            rhos = []
            print(n, k)
            for _ in tqdm.tqdm(range(NUM_EXPERIMENTS)):
                rhos += get_rho_list(n, False, k)
            if len(rhos) == 0:
                avg_rho = 0
            else:
                avg_rho = sum(rhos) / len(rhos)
            d['n'].append(n)
            d['k'].append(k)
            d['avg_rho'].append(avg_rho)
    
    df = pd.DataFrame(d)
    df.to_excel("paper/experiments/exp_voxel_rho.xlsx")

    print("Done!")
        
