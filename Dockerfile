# VB-FDML demo: repeats the simulation of Table I and Fig. 2a of the ICRA 2023 paper.
#
#   docker build -t vb-fdml:demo .
#
# Short run (10 trials per workspace and grid resolution, 210 localizations, about 13 minutes on 3 CPU cores):
#   docker run --rm --gpus all -e NVIDIA_DRIVER_CAPABILITIES=all vb-fdml:demo
# Full run, as in the paper (100 trials, 2100 localizations, about 2 hours):
#   docker run --rm --gpus all -e NVIDIA_DRIVER_CAPABILITIES=all -e TRIALS=100 vb-fdml:demo
# Without a GPU (OpenCL on the CPU with PoCL):
#   docker run --rm -e DEVICE=cpu vb-fdml:demo
#
# Two builds of the library are in the image: VARIANT=upstream (the code as released, default on a GPU) and
# VARIANT=zeroed (with docker/zero_buffers.patch, always used on the CPU, where the released code gives wrong voxels).
#
# Options (environment): VARIANT, TRIALS, NS ("50 100"), WORKSPACES ("random lab floor-plan"), JOBS, DEVICE, OUT_DIR.
FROM ubuntu:22.04

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      build-essential cmake ca-certificates curl \
      ocl-icd-opencl-dev opencl-headers pocl-opencl-icd clinfo \
      libcgal-dev libboost-all-dev libglew-dev libglm-dev libwxgtk3.0-gtk3-dev \
      python3-dev python3-numpy python3-pandas python3-matplotlib python3-tqdm \
 && rm -rf /var/lib/apt/lists/*

# The NVIDIA container runtime mounts the OpenCL library but not the file that announces it
RUN mkdir -p /etc/OpenCL/vendors && echo libnvidia-opencl.so.1 > /etc/OpenCL/vendors/nvidia.icd

# CGALPY, the authors' CGAL bindings that python/experiments needs: the last commit with Boost.Python (August 2022).
# Later commits use nanobind and other class names (no Aos2.Geometry_traits_2), so the experiments cannot import them.
# Only the kernel, the intersections, the segment arrangement and the point location are compiled.
RUN mkdir -p /opt/cgalpy \
 && curl -fsSL https://github.com/efifogel/cgal-python-bindings/archive/544ed6414871b6be5a17117b1b0605317d5b3ee2.tar.gz \
    | tar -xz --strip-components=1 -C /opt/cgalpy \
 && cmake -S /opt/cgalpy -B /opt/cgalpy/build -DCMAKE_BUILD_TYPE=Release \
      -DCGALPY_KERNEL_NAME=epec -DCGALPY_KERNEL_INTERSECTION_BINDINGS=ON \
      -DCGALPY_ARRANGEMENT_ON_SURFACE_2_BINDINGS=ON -DCGALPY_AOS2_POINT_LOCATION_BINDINGS=ON \
      -DCGALPY_BUILD_DOC=OFF \
 && cmake --build /opt/cgalpy/build --target CGALPY -j3

# Library and Python bindings. The GUI viewer is not compiled: it needs wxWidgets 3.1 or later (Ubuntu 22.04 has
# 3.0), but CMake looks for its libraries anyway.
COPY . /opt/vb-fdml
WORKDIR /opt/vb-fdml
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DVBFDML_BUILD_PYBINDINGS_DOC=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
 && cmake --build build --target vbfdmlpy -j3

# Second build with docker/zero_buffers.patch: the OpenCL kernels do not write every voxel of their output buffers,
# and the contents of a new buffer are undefined. VARIANT=zeroed uses this build.
RUN mkdir -p /opt/vb-fdml-zeroed && cp -r CMakeLists.txt cmake libs apps scripts /opt/vb-fdml-zeroed/ \
 && cd /opt/vb-fdml-zeroed && patch -p1 < /opt/vb-fdml/docker/zero_buffers.patch \
 && cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DVBFDML_BUILD_PYBINDINGS_DOC=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
 && cmake --build build --target vbfdmlpy -j3

ENV PYTHONPATH=/opt/cgalpy/build/src/libs/cgalpy:/opt/vb-fdml/python/experiments \
    MPLBACKEND=Agg PYTHONUNBUFFERED=1 PYTHONDONTWRITEBYTECODE=1
RUN useradd --create-home demo
USER demo
CMD ["bash", "docker/run_demo.sh"]
