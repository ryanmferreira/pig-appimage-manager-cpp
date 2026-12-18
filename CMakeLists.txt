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
    src/config.cpp
    src/ui/mainWindow.cpp
)

target_include_directories(pig PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(PkgConfig REQUIRED)

find_package(tomlplusplus REQUIRED)

pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)

target_link_libraries(pig PRIVATE PkgConfig::GTKMM tomlplusplus::tomlplusplus)

target_compile_options(pig PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wsign-conversion
)

include(GNUInstallDirs)

install(TARGETS pig
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES data/pig-appimage-manager.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
)

install(FILES assets/pig-appimage-manager.svg
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
)
