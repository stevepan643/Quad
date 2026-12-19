cmake_minimum_required(VERSION 3.14)
project(cgltf LANGUAGES C)

add_library(cgltf INTERFACE)
target_include_directories(cgltf INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_library(cgltf::cgltf ALIAS cgltf)
