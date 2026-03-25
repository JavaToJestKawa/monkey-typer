cmake_minimum_required(VERSION 3.27)
project(ProjektCPP)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
)

FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt.git
        GIT_TAG 10.2.1
)

FetchContent_MakeAvailable(SFML fmt)

add_executable(ProjektCPP
        src/main.cpp
        src/Game.cpp
        src/Game.h
)

target_link_libraries(ProjektCPP PRIVATE
        sfml-graphics
)