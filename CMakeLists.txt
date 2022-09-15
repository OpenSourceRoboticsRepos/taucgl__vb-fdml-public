cmake_minimum_required(VERSION 3.11-3.25)

project(
    VB-FDML
    VERSION 0.1
    DESCRIPTION "C++ Implementation of Voxel-Based Approximation of Manifold Intersection for a Few Distance Measurement Localization"
)

# Define options
option(BUILD_SHARED_LIBS "Build shared libs instead of static libs" ON)
option(VBFDML_WITH_PYBINDINGS "With python bindings" ON)
option(VBFDML_USE_STATIC_LIBS "Link with static libraries" OFF)
option(VBFDML_BUILD_DEV_DOC "Build the development documentation" OFF)
option(VBFDML_BUILD_PYBINDINGS_DOC "Build the documentation of the Python bindings" ON)

# Options
set(VBFDML_PROJECT_AUTHORS "Michael Bilevich")
set(VBFDML_PROJECT_EMAILS "michaelmoshe@mail.tau.ac.il")
set(VBFDML_PROJECT_URL "http://acg.cs.tau.ac.il/projects/in-house-projects/localization-with-few-distance-measurements")
set(Boost_NO_WARN_NEW_VERSIONS 1)


set(VBFDML_MODULES_REL_DIR cmake/modules)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/${VBFDML_MODULES_REL_DIR})
include(VBFDML_Macros)
include(VBFDML_Common)

# Use C++17 for this directory and its sub-directories.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# set( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin )
# set( CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib )
# set( CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# Offer the user the choice of overriding the installation directories
set(VBFDML_INSTALL_LIB_DIR lib CACHE PATH "Installation directory for libraries")
set(VBFDML_INSTALL_BIN_DIR bin CACHE PATH "Installation directory for executables")
set(VBFDML_INSTALL_INC_DIR include CACHE PATH "Installation directory for header files")
if(WIN32 AND NOT CYGWIN)
  set(VBFDML_DEF_INSTALL_CMAKE_DIR cmake)
else()
  set(VBFDML_DEF_INSTALL_CMAKE_DIR lib/cmake/fdml)
endif()
set(VBFDML_INSTALL_CMAKE_DIR ${VBFDML_DEF_INSTALL_CMAKE_DIR} CACHE PATH "Installation directory for CMake files")

add_subdirectory(libs)
add_subdirectory(apps)
