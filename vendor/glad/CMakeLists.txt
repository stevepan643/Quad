cmake_minimum_required(VERSION 4.2)
project(glad C)

set(CMAKE_C_STANDARD 11)

add_library(glad STATIC
        src/glad.c
)

target_include_directories(glad PUBLIC include)
