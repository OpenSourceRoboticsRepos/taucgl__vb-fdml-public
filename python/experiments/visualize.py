import math
import matplotlib.pyplot as plt
from matplotlib.figure import Figure

import vbfdml


def visualize_polygon(poly: vbfdml.Polygon2D):
    """
    Add a polygon plot to a given matplotlib figure
    """
    X = []
    Y = []
    for v in poly.get_vertices():
        X.append(v.x)
        Y.append(v.y)
    X.append(X[0])
    Y.append(Y[0])

    plt.plot(X, Y)

def visualize_prediction(pred: vbfdml.Prediction, arrow_size=0.05):
    """
    Add prediction arrow to a given matplotlib figure
    """
    x = pred.x
    y = pred.y
    dx = arrow_size * math.cos(pred.theta)
    dy = arrow_size * math.sin(pred.theta)
    plt.arrow(x, y, dx, dy, head_width=arrow_size) 