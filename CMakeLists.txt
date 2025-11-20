cmake_minimum_required(VERSION 3.15)
project(RayPong VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib 5.0 QUIET)

if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.0
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(raypong src/raypong.cpp)

target_link_libraries(raypong PRIVATE raylib)

# Impostazioni specifiche per piattaforma
if(WIN32)
    target_link_libraries(raypong PRIVATE winmm)
endif()

# Installazione (opzionale)
install(TARGETS raypong DESTINATION bin)

