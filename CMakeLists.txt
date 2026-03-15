cmake_minimum_required(VERSION 3.16)
project(game_text C)
set(CMAKE_C_FLAGS "-std=c99 -g -Wall -Wextra")
add_compile_options(--coverage)
add_link_options(--coverage)
link_directories(${CMAKE_SOURCE_DIR})

add_library(game STATIC
    game.c
    game_aux.c
    game_ext.c
    game_tools.c
)

add_executable(game_text game_text.c) 
add_executable(game_test_abentahar game_test_abentahar.c)
add_executable(game_test_rkhadrioui game_test_rkhadrioui.c)
add_executable(game_test_itadmouti game_test_itadmouti.c)
add_executable(game_test_welkhou game_test_welkhou.c)
add_executable(game_test_io game_test_io.c)
add_executable(game_random game_random.c)
add_executable(game_solve game_solve.c)



target_link_libraries(game_text PRIVATE game)
target_link_libraries(game_test_abentahar PRIVATE game)
target_link_libraries(game_test_rkhadrioui PRIVATE game)
target_link_libraries(game_test_itadmouti PRIVATE game)
target_link_libraries(game_test_welkhou PRIVATE game)
target_link_libraries(game_test_io PRIVATE game)
target_link_libraries(game_random PRIVATE game)
target_link_libraries(game_solve PRIVATE game)

include(CTest)
enable_testing()

add_test(test_abentahar_dummy ./game_test_abentahar dummy)
add_test(test_rkhadrioui_dummy ./game_test_rkhadrioui dummy)
add_test(test_itadmouti_dummy ./game_test_itadmouti dummy)
add_test(test_welkhou_dummy ./game_test_welkhou dummy)

add_test(NAME abentahar COMMAND game_test_abentahar)
add_test(NAME rkhadrioui COMMAND game_test_rkhadrioui)
add_test(NAME itadmouti COMMAND game_test_itadmouti)
add_test(NAME welkhou COMMAND game_test_welkhou)
add_test(NAME io COMMAND game_test_io)

