cmake_minimum_required(VERSION 3.10)

project(ACOS-threads)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include_directories(include)

add_executable(ACOS-threads
    src/main.cpp
    src/reader.cpp
    src/search.cpp
)
target_link_libraries(ACOS-threads PRIVATE Threads::Threads)

enable_testing()
add_executable(test_search
    tests/test_search.cpp
    src/search.cpp
)
target_link_libraries(test_search PRIVATE Threads::Threads)
add_test(NAME SearchTests COMMAND test_search)

add_executable(benchmark
    benchmark/benchmark.cpp
    src/search.cpp
)
target_link_libraries(benchmark PRIVATE Threads::Threads)

set_target_properties(benchmark PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)