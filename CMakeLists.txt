cmake_minimum_required(VERSION 4.2)
project(Quad C CXX)

set(CMAKE_C_STANDARD 11)

add_subdirectory(vendor/glfw)
add_subdirectory(vendor/glad)
add_subdirectory(vendor/cglm)
add_subdirectory(vendor/tinyobjloader)
add_subdirectory(vendor/miniaudio)
add_subdirectory(vendor/uthash)
add_subdirectory(vendor/cgltf)
add_subdirectory(vendor/stb)
add_subdirectory(vendor/joltc)
add_subdirectory(vendor/flecs)

include_directories(Quad src)

add_executable(Quad
        src/main.c

        src/render/r_mesh.c
        src/render/r_shader.c
        src/render/r_texture.c
        src/render/r_material.c
        src/render/r_camera.c

        src/resource/re_manager.c
        src/resource/re_mesh.c
        src/resource/re_texture.c
        src/resource/re_material.c

        src/game/g_game.c
        src/game/g_player.c

        src/core/u_file.c
        src/asset/u_obj.c

        src/physics/p_aabb.c
)

target_link_libraries(Quad PUBLIC glfw glad cglm tinyobjloader_c miniaudio uthash cgltf stb joltc flecs)
