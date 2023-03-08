# Voxel-Based Approximation of Manifold Intersection for a Few-Distance-Measurements Localization #

This is a C++ library (with optional Python bindings) for computing robot localization using only a few distance measurements.

A faster, minimal, single header implementation of the same algorithm (as well as Python bindings) can be found here: 
[https://bitbucket.org/taucgl/vb-fdml-nano-public/src/main/](https://bitbucket.org/taucgl/vb-fdml-nano-public/src/main/)


## Project Structure

* The main C++ library (called "vbfdml") code can be found in `libs/vbfdml`
* The C++ code for the Python binding of the library (called "vbfdmlpy") can be bound in `libs/vbfdmlpy`
* A C++ GUI interface for experimneting with workspaces and measurements is in `apps/vbfdml_viewer`
* The experiments presented in the paper are in `python/experiments`

When building using CMake, the location of all executables and libraries can be found in the `build` directory,
under the corresponding directory name of the source code.

## Installation and Usage

Use CMake to build the C++ library, the GUI viewer and the Python bindings.

### Installation for Windows

1. Install vcpkg: https://vcpkg.io/en/index.html
2. Install CMake: https://cmake.org/download/
3. Recommended: Install Visual Studio Code with the "C/C++ Extension Pack" as an IDE
4. Set the CMAKE toolchain to vcpkg:
    1. In Visual Studio Code, press: Ctrl + Shift + P and type: "Preferences: Open Settings (JSON)"
    2. Append to the JSON file the follwing (replace {vcpkg_install_path} with your actual install path): `"cmake.configureSettings": { "CMAKE_TOOLCHAIN_FILE": "{vcpkg_install_path}/scripts/buildsystems/vcpkg.cmake" }}`
    3. If exists, delete the project's build folder
6. Run: `vcpkg install glew:x64-windows`
7. Run: `vcpkg install glm:x64-windows`
9. Run: `vcpkg install wxwidgets:x64-windows`
10. Run: `vcpkg install cgal:x64-windows`
11. Run: `vcpkg install boost-program-options:x64-windows`
12. Run: `vcpkg install boost-python:x64-windows`
13. Download the `get-pip.py` script: https://bootstrap.pypa.io/get-pip.py
14. Run: `cd <path to vcpkg>\downloads\tools\python\python-3.10.5-x64`
15. Run: `python <path to get-pip.py>`
16. Run: `Scripts\pip.exe install numpy`
17. In CMD, return back to the root `vcpkg` directory
18. Run: `vcpkg remove boost-python:x64-windows`
19. Follow the instructions in the following comment: https://github.com/microsoft/vcpkg/issues/5732#issuecomment-554746190
20. Delete the `AppData\Local\vcpkg\archives` folder
21. Run: `vcpkg install boost-python:x64-windows`
22. Run: `cd <path to vcpkg>\installed\x64-windows\tools\python3`
23. Run: `python <path to get-pip.py>`
24. Run: `Scripts\pip.exe install build`
25. Build the library in 'Release' configuration

### Installation for MacOS (Tested in Intel, Monterey 12.4)

1. Make sure that you have the "Command Line Tools for XCode" installed: https://developer.apple.com/download/all/ (for the AppleClang compiler)
2. Install Homebrew: https://brew.sh
3. Install CMake: https://cmake.org/download/
4. Recommended: Install Visual Studio Code with the "C/C++ Extension Pack" as an IDE
6. Run: `brew install glew`
7. Run: `brew install glm`
9. Run: `brew install wxwidgets`
10. Run: `brew install cgal`

### Installation for Ubuntu

NOTE: Currently not compiling for Linux

1. Run: `sudo apt-get install build-essential`
2. Run: `sudo apt-get install libglew-dev`
3. Run: `sudo apt-get install libglm-dev`
4. Run: `sudo apt-get install libwxgtk3.0-gtk3-dev`
5. Run: `sudo apt-get install libcgal-dev`
6. Run: `sudo apt install ocl-icd-opencl-dev`
7. Run: `sudo apt-get install libboost-all-dev`
7. Run: `sudo apt-get install cmake`