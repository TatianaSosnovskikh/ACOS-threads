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

enable_testing()
add_executable(test_search
    tests/test_search.cpp
    src/search.cpp
)
add_test(NAME SearchTests COMMAND test_search)

add_executable(benchmark
    benchmark/benchmark.cpp
    src/search.cpp
)

set_target_properties(benchmark PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)