cmake_minimum_required(VERSION 3.10)
project(BuildScript C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(programa main.c)
target_compile_options(programa PRIVATE -Wall -Wextra)
