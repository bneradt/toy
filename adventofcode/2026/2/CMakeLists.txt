cmake_minimum_required(VERSION 4.0)

project(aoc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(aoc aoc.cc)
target_compile_options(aoc PRIVATE -g -Wall -Werror -pedantic -Wextra)
