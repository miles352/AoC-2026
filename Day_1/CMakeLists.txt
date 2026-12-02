cmake_minimum_required(VERSION 4.0)
project(Day_1)

set(CMAKE_CXX_STANDARD 26)

add_executable(Day_1 main.cpp)
target_compile_options(Day_1 PRIVATE -fconstexpr-ops-limit=1000000000)
