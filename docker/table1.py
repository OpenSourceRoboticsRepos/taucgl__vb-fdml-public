#!/usr/bin/env python3
"""Repeat the simulation of Table I and Fig. 2a (Section IV-D) with the authors' own experiment functions.

Each trial calls test_accuracy() of python/experiments/exp_accuracy.py, unchanged. Added here: fixed random
seeds, the resolutions listed in the paper, and a new process every few trials, because the Python bindings
never free their voxel grids (about 1 GB per trial at n = 200).
"""
import csv
import math
import multiprocessing
import os
import pathlib
import random
import sys
import tempfile
import time

ROOT = pathlib.Path(__file__).resolve().parent.parent
# Table I: L-success rate (%), W-success rate (%), number of estimates; 7 resolutions x 100 trials each
PAPER = {"random": (90.14, 100.0, 31.92), "lab": (95.28, 100.0, 10.73), "floor-plan": (80.43, 100.0, 88.77)}
PAPER_TRIALS = 700
RHO = 510  # paper, Section IV-D
FIELDS = ["workspace", "n", "seed", "l_success", "l_error", "w_success", "w_error", "estimates", "seconds"]


def upper_bound(n):
    """UB(n) of Fig. 2a: the lower estimate of Equation 15 with rho = 510."""
    return 2 * (3 * RHO / (4 * math.pi)) ** (1 / 3) / n


def use_cpu(vbfdml):
    """The experiments ask for a GPU device; ask for a CPU device instead."""
    single, intersect = vbfdml.single_measurement, vbfdml.do_intersect
    vbfdml.single_measurement = lambda poly, m, be, n, _gpu: single(poly, m, be, n, False)
    vbfdml.do_intersect = lambda a, b, n, conv, _gpu: intersect(a, b, n, conv, False)


def run_chunk(job):
    """Run some trials in one process and return one row per trial."""
    workspace, n, seeds = job
    import vbfdml
    if os.environ.get("DEVICE") == "cpu":
        use_cpu(vbfdml)
    import exp_accuracy

    pw = be = None
    if workspace == "lab":  # the script asks for lab_refined4.poly, which is this file under another name
        pw, be = exp_accuracy.PolygonWrapper(), vbfdml.BoxExtent3(6.5, 5, 2 * math.pi, 0, 0, 0)
        pw.from_file(str(ROOT / "resources/polygons/lab.poly"))
    elif workspace == "floor-plan":
        pw, be = exp_accuracy.PolygonWrapper(), vbfdml.BoxExtent3(40, 20, 2 * math.pi, 2, 0, 0)
        pw.from_file(str(ROOT / "resources/polygons/checkpoint.poly"))

    rows = []
    for seed in seeds:
        random.seed(f"{workspace}/{n}/{seed}")
        start = time.time()
        l_ok, l_err, w_ok, w_err, count = exp_accuracy.test_accuracy(n, pw, be)
        rows.append([workspace, n, seed, int(bool(l_ok)), l_err, int(bool(w_ok)), w_err, count,
                     round(time.time() - start, 3)])
    return rows


def mean(values):
    values = list(values)
    return sum(values) / len(values) if values else float("nan")


def main():
    trials = int(os.environ.get("TRIALS", "10"))
    first_seed = int(os.environ.get("SEED", "0"))
    ns = [int(n) for n in os.environ.get("NS", "50 75 100 125 150 175 200").split()]
    workspaces = os.environ.get("WORKSPACES", "random lab floor-plan").split()
    out_dir = pathlib.Path(os.environ.get("OUT_DIR") or tempfile.mkdtemp(prefix="vbfdml_"))

    seeds = range(first_seed, first_seed + trials)
    jobs = [(w, n, seeds[i:i + 5]) for n in ns for w in workspaces for i in range(0, trials, 5)]
    rows = []
    with multiprocessing.get_context("spawn").Pool(int(os.environ.get("JOBS", "3")), maxtasksperchild=1) as pool:
        for done, chunk in enumerate(pool.imap_unordered(run_chunk, jobs), 1):
            rows += chunk
            if done % 20 == 0 or done == len(jobs):
                print(f"[demo] {len(rows)}/{trials * len(ns) * len(workspaces)} trials", flush=True)
    rows.sort(key=lambda r: (r[0], r[1], r[2]))
    with open(out_dir / "trials.csv", "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(FIELDS)
        writer.writerows(rows)

    failures = []
    print("\nW-error (mean over W-successes) by resolution, as in Fig. 2a")
    print(f"{'workspace':11s} {'n':>4s} {'L-succ%':>8s} {'W-succ%':>8s} {'W-error':>8s} {'UB(n)':>7s} "
          f"{'estimates':>9s} {'s/trial':>8s}")
    for w in workspaces:
        for n in ns:
            sel = [r for r in rows if r[0] == w and r[1] == n]
            err = mean(r[6] for r in sel if r[5])
            print(f"{w:11s} {n:4d} {100 * mean(r[3] for r in sel):8.1f} {100 * mean(r[5] for r in sel):8.1f} "
                  f"{err:8.4f} {upper_bound(n):7.4f} {mean(r[7] for r in sel):9.2f} {mean(r[8] for r in sel):8.2f}")
            if not err <= upper_bound(n):
                failures.append(f"{w} n={n}: W-error {err:.4f} above UB(n) {upper_bound(n):.4f}")

    print(f"\nTable I, {trials * len(ns)} trials per workspace (paper: {PAPER_TRIALS})")
    print(f"{'workspace':11s} {'L-success %':>20s} {'W-success %':>20s} {'estimates':>20s}")
    for w in workspaces:
        sel = [r for r in rows if r[0] == w]
        ours = 100 * mean(r[3] for r in sel), 100 * mean(r[5] for r in sel), mean(r[7] for r in sel)
        cells = [f"{a:.2f} (paper {b:.2f})" for a, b in zip(ours, PAPER[w])]
        print(f"{w:11s} {cells[0]:>20s} {cells[1]:>20s} {cells[2]:>20s}")
        p = PAPER[w][0] / 100
        tolerance = max(5.0, 300 * math.sqrt(p * (1 - p) * (1 / len(sel) + 1 / PAPER_TRIALS)))
        if abs(ours[0] - PAPER[w][0]) > tolerance:
            failures.append(f"{w}: L-success {ours[0]:.2f}, paper {PAPER[w][0]} +/- {tolerance:.1f}")
        if ours[1] < 99:
            failures.append(f"{w}: W-success {ours[1]:.2f}, paper 100")
        if len(sel) >= PAPER_TRIALS and abs(ours[2] / PAPER[w][2] - 1) > 0.2:
            failures.append(f"{w}: {ours[2]:.2f} estimates, paper {PAPER[w][2]} +/- 20 %")

    print(f"\n[demo] per-trial results: {out_dir / 'trials.csv'}")
    for failure in failures:
        print(f"[demo] check failed: {failure}")
    print(f"[demo] RESULT: {'FAIL' if failures else 'PASS'}")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
