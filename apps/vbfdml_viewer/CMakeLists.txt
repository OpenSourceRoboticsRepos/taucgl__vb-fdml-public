cmake_minimum_required(VERSION 3.11-3.25)

project(vbfdml_viewer)

if(MSVC)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-DwxDEBUG_LEVEL=0)
endif()

find_package(OpenCL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)
find_package(CGAL REQUIRED COMPONENTS Core)
find_package(wxWidgets REQUIRED COMPONENTS net core base aui propgrid gl)
include_directories(SYSTEM ${OpenCL_INCLUDE_DIRS} ${GLEW_INCLUDE_DIRS} ${GLM_INCLUDE_DIRS})
include(${wxWidgets_USE_FILE})

link_libraries(${GLEW_LIBRARIES})

# OpenCL For apple
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    set(LIBS ${LIBS} ${OPENCL_Libraries})
    set(CMAKE_EXE_LINKER_FLAGS "-framework OpenCL -rpath @loader_path/../Frameworks/")
endif()

add_executable(
    viewer
    # src/main.cpp
    src/viewer.cpp
    src/viewer_data.cpp
    src/viewer_window.cpp
    src/viewer_2d.cpp
    src/viewer_3d.cpp
    ui/noname.cpp
)
target_include_directories(viewer PUBLIC ${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR}/ui)
target_link_libraries(viewer PRIVATE vbfdml OpenCL::OpenCL GLEW::glew ${wxWidgets_LIBRARIES})
target_compile_features(viewer PUBLIC cxx_std_20)
set_target_properties(viewer PROPERTIES 
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)