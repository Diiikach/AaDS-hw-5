cmake_minimum_required(VERSION 3.10)
project(hyperloglog_analysis CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)

include_directories(include)

add_executable(hll_analysis
    src/main.cpp
    src/random_stream.cpp
    src/hash_func.cpp
    src/hyperloglog.cpp
)

target_compile_options(hll_analysis PRIVATE -O2 -Wall -Wextra)
