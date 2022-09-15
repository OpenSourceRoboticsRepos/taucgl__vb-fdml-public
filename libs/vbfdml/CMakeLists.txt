cmake_minimum_required(VERSION 3.11-3.25)

project(vbfdml)

find_package(OpenCL REQUIRED)
find_package(CGAL REQUIRED COMPONENTS Core)
include_directories(SYSTEM ${OpenCL_INCLUDE_DIRS})

# OpenCL For apple
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    # set(LIBS ${LIBS} ${OpenCL_LIBRARIES})
    set(CMAKE_EXE_LINKER_FLAGS "-framework OpenCL -rpath @loader_path/../Frameworks/")
endif()

add_library(
    vbfdml
    STATIC
    src/marching_voxels.cpp
    src/vbfdml.cpp
)

target_include_directories(vbfdml PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(vbfdml PRIVATE CGAL::CGAL ${OpenCL_LIBRARIES})
target_compile_features(vbfdml PUBLIC cxx_std_20)