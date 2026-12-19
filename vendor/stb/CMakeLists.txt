cmake_minimum_required(VERSION 3.14)
project(stb LANGUAGES C)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_library(stb::stb ALIAS stb)
