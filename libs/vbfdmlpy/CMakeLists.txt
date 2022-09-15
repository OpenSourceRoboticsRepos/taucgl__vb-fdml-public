set(VBFDML_LIB_DIR "${CMAKE_BINARY_DIR}/libs/vbfdml")
set(VBFDMLPY_LIB_DIR "${CMAKE_BINARY_DIR}/libs/vbfdmlpy")
set(VBFDMLPY_LIB_NAME "vbfdml")
set(VBFDMLPY_MODULES ${VBFDMLPY_LIB_NAME})

# Define generated directories
set (GENERATED_BASE_DIR "${VBFDML_LIB_DIR}")
set (GENERATED_DIR "${CMAKE_BINARY_DIR}/libs/vbfdml/generated")
set (GENERATED_LIB_DIR "${GENERATED_BASE_DIR}/lib/generated")
set (GENERATED_INC_DIR "${GENERATED_BASE_DIR}/include/generated")

# Rename ".dylib" to ".so" in macOS
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
set (CMAKE_SHARED_MODULE_SUFFIX .so)
endif()

#### Add Packages
find_package(Python3 ${VBFDML_PY_MIN_VERSION} COMPONENTS Interpreter Development)
set (VBFDML_PY_MAJOR_DOT_MINOR_VERSION
  "${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}")
set(VBFDML_PY_MAJOR_MINOR_VERSION
  "${Python3_VERSION_MAJOR}${Python3_VERSION_MINOR}")
set(VBFDML_INSTALL_PYTHON_DIR
  "${VBFDML_INSTALL_LIB_DIR}/Python${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}/dist-packages"
    CACHE PATH "Installation directory for Python files")

find_package(PythonLibs ${VBFDML_PY_MAJOR_DOT_MINOR_VERSION} EXACT REQUIRED)
find_package(Boost ${VBFDML_BOOST_MIN_VERSION} REQUIRED COMPONENTS
  system thread program_options
  python${VBFDML_PY_MAJOR_MINOR_VERSION} numpy${VBFDML_PY_MAJOR_MINOR_VERSION})
find_package(OpenCL REQUIRED)
include_directories(SYSTEM ${OpenCL_INCLUDE_DIRS})

# OpenCL For apple
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    set(LIBS ${LIBS} ${OpenCL_LIBRARIES})
    set(CMAKE_EXE_LINKER_FLAGS "-framework OpenCL -rpath @loader_path/../Frameworks/")
endif()

# Add include directories
include_directories(include)
include_directories(../vbfdml/include)
include_directories(${VBFDML_LIB_DIR}/include)
include_directories(${Boost_INCLUDE_DIR})
include_directories(${PYTHON_INCLUDE_DIRS})
include_directories(${GENERATED_INC_DIR})

# Add defines
add_definitions(-DVBFDML_VBFDMLPY_SOURCE)
add_definitions(-DVBFDMLPY_LIB)

add_library(vbfdmlpy SHARED src/vbfdmlpy.cpp)
target_link_libraries(vbfdmlpy PRIVATE
  vbfdml
  ${OpenCASCADE_LIBRARIES}
  ${Boost_LIBRARIES}
  ${PYTHON_LIBRARIES}
  ${CMAKE_DL_LIBS}
  ${OpenCL_LIBRARIES}
  ${EXTRA_LIBS})
# don't prepend wrapper library name with lib
set_target_properties(vbfdmlpy PROPERTIES PREFIX "")
set_target_properties(vbfdmlpy PROPERTIES OUTPUT_NAME VBFDML)
set (VBFDMLPY_LIBRARY_SUFFIX ".so")
if(WIN32)
  set (VBFDMLPY_LIBRARY_SUFFIX ".pyd")
  set_target_properties(vbfdmlpy PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
  set (VBFDMLPY_LIBRARY_SUFFIX ".so")
  set_target_properties(vbfdmlpy PROPERTIES BUNDLE ON)
endif()
set_target_properties(vbfdmlpy PROPERTIES OUTPUT_NAME ${VBFDMLPY_LIB_NAME})
# Use a generator expression to get rid of per-configuration subdirectory
# appended by Multi-configuration generators (e.g Visual Studio)
# https://cmake.org/cmake/help/latest/prop_tgt/LIBRARY_OUTPUT_DIRECTORY.html
set_target_properties(vbfdmlpy PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${VBFDMLPY_LIB_DIR}/$<0:>)
set (VBFDMLPY_TARGET_LINKER_FILE "${VBFDMLPY_LIB_NAME}${VBFDMLPY_LIBRARY_SUFFIX}")

################################################################################
# Documentation
################################################################################

if (VBFDML_BUILD_DEV_DOC)
  # Doxygen
  find_package(Doxygen)

  set (VBFDML_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})

  if(DOXYGEN_FOUND)
    add_custom_command(
      OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
      COMMAND "${CMAKE_COMMAND}"
      "-DFILE_IN=${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in"
      "-DFILE_OUT=${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
      "-DVBFDML_SOURCE_DIR=${VBFDML_SOURCE_DIR}"
      -P "${VBFDML_MODULE_DIR}/BuildTimeFile.cmake"
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in")

    set(VBFDML_CPP_DOC_DEPENDS
      ${VBFDML_SRC_FILES}
      ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

    add_custom_command(
      OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/doxygen.stamp"
      WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
      COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
      COMMAND "${CMAKE_COMMAND}" -E touch "${CMAKE_CURRENT_BINARY_DIR}/doxygen.stamp"
      DEPENDS ${VBFDML_CPP_DOC_DEPENDS}
      COMMENT "Generating API documentation with Doxygen" VERBATIM)
    list(APPEND VBFDML_CPP_DOC_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/doxygen.stamp")
    add_custom_target(
      VBFDML_CPP_DOC
      DEPENDS ${VBFDML_CPP_DOC_DEPENDS})
    if(NOT TARGET doc)
      add_custom_target(doc)
    endif()
    add_dependencies(doc VBFDML_CPP_DOC)
  endif(DOXYGEN_FOUND)
endif()

if (VBFDML_BUILD_PYBINDINGS_DOC)
  # Sphinx
  find_package(Sphinx)

  if(Sphinx_FOUND)
    add_sphinx_document(${VBFDMLPY_LIB_NAME}
      MODULES "${VBFDMLPY_MODULES}"
      AUTHORS "${VBFDML_PROJECT_AUTHORS}"
      CONF_FILE "${CMAKE_CURRENT_LIST_DIR}/doc/source/conf.py"
      INDEX_FILE "${CMAKE_CURRENT_LIST_DIR}/doc/source/index.rst")
  else()
    message(WARNING "No Sphinx found. Documentation target not available.")
  endif()
endif()

################################################################################
# Stubs (Type Annotation)
################################################################################
# Copy stubs
set (VBFDMLPY_SRC_STUBS_DIR "${CMAKE_CURRENT_LIST_DIR}/stubs")
set (VBFDMLPY_STUBS_SRC_FILES vbfdml.pyi)
foreach(name IN LISTS VBFDMLPY_STUBS_SRC_FILES)
  set (VBFDMLPY_STUBS ${VBFDMLPY_STUBS} ${VBFDMLPY_LIB_DIR}/${name})
  configure_file(${VBFDMLPY_SRC_STUBS_DIR}/${name} ${VBFDMLPY_LIB_DIR}/${name})
endforeach()

################################################################################
# Setup
################################################################################
# Copy setup
set (VBFDML_SRC_SETUP_DIR "${CMAKE_CURRENT_LIST_DIR}")
configure_file(${VBFDML_SRC_SETUP_DIR}/setup.py ${VBFDMLPY_LIB_DIR}/setup.py)
configure_file(${VBFDML_SRC_SETUP_DIR}/README.rst ${VBFDMLPY_LIB_DIR}/README.rst)
set (VBFDML_SETUP_FILES ${VBFDMLPY_LIB_DIR}/setup.py ${VBFDMLPY_LIB_DIR}/README.rst)


################################################################################
# Post build
################################################################################
# Setup application
set (VBFDML_BUILD_OUTPUT_DIR "${VBFDMLPY_LIB_DIR}/dist")
set (VBFDML_TAR ${VBFDML_BUILD_OUTPUT_DIR}/vbfdml-1.0.tar.gz)
set (VBFDML_WHL ${VBFDML_BUILD_OUTPUT_DIR}/vbfdml-1.0-py3-none-any.whl)
set (VBFDML_BUILD_OUTPUT ${VBFDML_TAR} ${VBFDML_WHL})
set (VBFDML_BUILD_CMD ${Python3_EXECUTABLE})
set (VBFDML_BUILD_ARGS -m build ${VBFDMLPY_LIB_DIR})
set (VBFDML_BUILD_DEPENDS vbfdmlpy ${VBFDMLPY_STUBS} ${VBFDML_SETUP_FILES})

# Rename ".dylib" to ".so" in macOS
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
add_custom_target(RenameLibOSX ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${VBFDMLPY_LIB_DIR}/${VBFDMLPY_LIB_NAME}.dylib ${VBFDMLPY_LIB_DIR}/${VBFDMLPY_TARGET_LINKER_FILE}
    DEPENDS ${VBFDML_BUILD_DEPENDS}
)
endif()

add_custom_command(
  OUTPUT ${VBFDML_BUILD_OUTPUT}
  COMMAND ${VBFDML_BUILD_CMD}
  ARGS ${VBFDML_BUILD_ARGS}
  DEPENDS ${VBFDML_BUILD_DEPENDS})


# if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
# add_custom_target(VBFDML_BUILD ALL DEPENDS ${RenameLibOSX} ${VBFDML_BUILD_OUTPUT})
# else()
add_custom_target(VBFDML_BUILD ALL DEPENDS ${VBFDML_BUILD_OUTPUT})
# endif()
################################################################################
# Installation
################################################################################
set_property(TARGET vbfdmlpy PROPERTY INSTALL_RPATH_USE_LINK_PATH TRUE)

install(FILES ${VBFDMLPY_STUBS} DESTINATION ${VBFDML_INSTALL_PYTHON_DIR})
