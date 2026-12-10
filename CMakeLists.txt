cmake_minimum_required(VERSION 3.21)

project(SnakeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EXE_NAME SnakeGame)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(${EXE_NAME} ${SRC_FILES}
    src/app/application.cpp
    src/core/renderer.h
    src/core/renderer.cpp
    src/core/window.h
    src/core/window.cpp
    src/game/grid.h
    src/game/game.h
    src/game/food.h
    src/game/food.cpp
    src/app/app_context.h
    src/game/game.cpp
    src/game/snake.h
    src/game/snake.cpp
    src/input/input_manager.h
    src/input/input_manager.cpp
    src/game/grid.cpp
    src/core/colors.h)

target_include_directories(${EXE_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/lib"
)

target_link_directories(${EXE_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}/lib"
)

target_link_libraries(${EXE_NAME} PRIVATE
    SDL3
    SDL3_image
    SDL3_ttf
    SDL3_mixer
)

set_target_properties(${EXE_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "@loader_path/lib"
)