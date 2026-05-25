# This file was automatically generated for projects
# without default 'CMakeLists.txt' file.
# Updated to support C and C++ files

FILE(GLOB_RECURSE app_sources 
    ${CMAKE_SOURCE_DIR}/src/*.c
    ${CMAKE_SOURCE_DIR}/src/*.cpp
    ${CMAKE_SOURCE_DIR}/src/*.cc
)

idf_component_register(SRCS ${app_sources})
