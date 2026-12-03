cmake_minimum_required(VERSION 3.10)

project(ACOS-threads)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(ACOS-threads
    src/main.cpp
    src/reader.cpp
    src/search.cpp
)