# CLAUDE.md

VB-FDML (ICRA 2023): finds the pose (x, y, theta) of a range sensor in a known polygon from 2 to 6 distance
measurements. Each measurement gives a surface in the pose space; the surfaces are approximated on an n x n x n voxel
grid (OpenCL), thickened by one voxel, intersected, and the connected components of the result are the candidate poses.
No network, no training, no ROS.

## Layout

- `libs/vbfdml/`: C++ library. `src/marching_voxels.cpp` (grid and sign test), `src/vbfdml.cpp` (`SingleMeasurement`,
  `DoIntersect`, `PolygonFilter` with CGAL, `Predict`), `include/vbfdml_kernels.h` (OpenCL kernels as strings).
- `libs/vbfdmlpy/`: Boost.Python bindings, module `vbfdml`.
- `apps/vbfdml_viewer/`: wxWidgets/OpenGL viewer; needs wxWidgets 3.1 or later.
- `python/experiments/`: `exp_accuracy.py` (Table I, Fig. 2a), `exp_voxel_rho.py` (supplementary Table 1). They need
  `CGALPY`, the group's own CGAL bindings, for the ground-truth ray casting and point location.
- `resources/polygons/`: `lab.poly` (the `lab` workspace), `checkpoint.poly` (`floor-plan`).

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DVBFDML_BUILD_PYBINDINGS_DOC=OFF
cmake --build build --target vbfdmlpy -j3      # build/libs/vbfdmlpy/vbfdml.so
```

## Things to know

- The library always uses the first OpenCL platform and, by default, its GPU. OpenCL errors are only checked with
  `assert`, so a Release build ignores them.
- `VoxelBuffer` memory is never freed by the Python bindings: about 1 GB per trial at n = 200.
- `exp_accuracy.py --poly lab` asks for `lab_refined4.poly`, which is not here; the vb-fdml-nano-public repository has
  it, and it is identical to `lab.poly`. The script also writes to `paper/experiments/`, which does not exist.

## Docker (added for the replication)

- `Dockerfile`: Ubuntu 22.04, the bindings and CGALPY (last Boost.Python commit). Usage in its header.
- `docker/run_demo.sh`: chooses NVIDIA or PoCL (CPU) as the OpenCL platform.
- `docker/table1.py`: runs `exp_accuracy.test_accuracy()` for the seven resolutions of the paper and compares with
  Table I and Fig. 2a. `TRIALS=100` repeats the paper's full experiment.
