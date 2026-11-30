cmake_minimum_required(VERSION 3.16)
project(KamusGimmickCpp VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Temukan paket SDL2
find_package(SDL2 REQUIRED)

include_directories(
    include
    libs
    libs/imgui
    ${SDL2_INCLUDE_DIRS}
)

set(SOURCES
    src/main.cpp
    libs/imgui/imgui.cpp
    libs/imgui/imgui_draw.cpp
    libs/imgui/imgui_tables.cpp
    libs/imgui/imgui_widgets.cpp
    libs/imgui/imgui_impl_sdl2.cpp
    libs/imgui/imgui_impl_sdlrenderer2.cpp
)

add_executable(kamus_app ${SOURCES})

target_link_libraries(kamus_app PRIVATE
    ${SDL2_LIBRARIES}
    ${CMAKE_DL_LIBS}
)

# Salin folder data & assets ke folder executable (hanya jika foldernya ada)
foreach(RES_DIR data assets)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${RES_DIR})
        add_custom_command(TARGET kamus_app POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_CURRENT_SOURCE_DIR}/${RES_DIR}
                $<TARGET_FILE_DIR:kamus_app>/${RES_DIR}
        )
    endif()
endforeach()

# Unit test CustomHashMap (jalankan: ctest atau ./test_hashmap dari root proyek)
enable_testing()
add_executable(test_hashmap tests/test_hashmap.cpp)
add_test(NAME test_hashmap COMMAND test_hashmap WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# Benchmark & kamus versi CLI (tanpa jendela GUI, hanya butuh header SDL2)
add_executable(benchmark_hashmap tests/benchmark_hashmap.cpp)
add_executable(cli_kamus tools/cli_kamus.cpp)
