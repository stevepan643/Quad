find_package(PkgConfig REQUIRED)

pkg_check_modules(CUNIT REQUIRED IMPORTED_TARGET cunit)

add_executable(layer_test layer_test.c)
target_link_libraries(layer_test PRIVATE QuadCore PkgConfig::CUNIT)
add_test(NAME layer_test COMMAND layer_test WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})

add_executable(game_test game_test.c)
target_link_libraries(game_test PRIVATE QuadCore PkgConfig::CUNIT)
add_test(NAME game_test COMMAND game_test WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})