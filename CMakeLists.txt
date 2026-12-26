cmake_minimum_required(VERSION 4.5)

project(BlaadPapers
    DESCRIPTION "Fast & clean wallpaper manager"
    VERSION 0.5.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(shared)
add_subdirectory(cli)
add_subdirectory(gui)

if(WIN32)
    add_subdirectory(packaging/windows)
endif()
