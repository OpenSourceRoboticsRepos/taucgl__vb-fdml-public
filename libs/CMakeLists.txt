cmake_minimum_required(VERSION 3.11-3.25)

add_subdirectory(vbfdml)
if (VBFDML_WITH_PYBINDINGS)
  add_subdirectory(vbfdmlpy)
endif ()
