cmake_minimum_required(VERSION 3.14)
project(uthash LANGUAGES C)

add_library(uthash INTERFACE)
target_include_directories(uthash INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)