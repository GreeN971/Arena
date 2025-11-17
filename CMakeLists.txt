cmake_minimum_required(VERSION 3.20.1)
project(arena VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

list(APPEND ARENASOURCES
    src/main.cpp
)

add_executable(arena ${ARENASOURCES})

target_include_directories(arena PRIVATE include)