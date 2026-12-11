cmake_minimum_required(VERSION 3.25)

project(pig-appimage-manager VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(pig
    src/main.cpp
    src/arguments.cpp
    src/fileManagement.cpp
    src/scanApps.cpp
    src/utils.cpp
)

target_include_directories(pig PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
