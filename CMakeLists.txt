cmake_minimum_required(VERSION 4.2)
project(Quad C)

set(CMAKE_C_STANDARD 11)

add_subdirectory(vendor/glfw)
add_subdirectory(vendor/glad)
add_subdirectory(vendor/cglm)
add_subdirectory(vendor/tinyobjloader)
add_subdirectory(vendor/miniaudio)
add_subdirectory(vendor/uthash)
add_subdirectory(vendor/cgltf)
add_subdirectory(vendor/stb)

add_executable(Quad
        src/main.c
        src/r_mesh.c
        src/r_shader.c
        src/r_material.c
        src/r_object.c
        src/r_camera.c
        src/u_file.c
        src/u_obj.c
        src/g_game.c
        src/g_player.c
        src/p_aabb.c
        src/g_asset.h
        src/r_texture.h
        src/r_texture.c
        src/g_manager.h
        src/g_manager.c
)

target_link_libraries(Quad PUBLIC glfw glad cglm tinyobjloader_c miniaudio uthash cgltf stb)
