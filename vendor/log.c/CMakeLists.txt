cmake_minimum_required(VERSION 4.2)
project(logc C)

set(CMAKE_C_STANDARD 11)

add_library(logc STATIC
        src/log.c
)

target_compile_definitions(logc PRIVATE LOG_USE_COLOR)
target_include_directories(logc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)