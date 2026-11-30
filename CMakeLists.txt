cmake_minimum_required(VERSION 3.16)
project(KamusGimmickCpp VERSION 1.0 LANGUAGES CXX)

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

# Salin folder data dan assets ke direktori build otomatis
add_custom_command(TARGET kamus_app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:kamus_app>/data
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:kamus_app>/assets
)
