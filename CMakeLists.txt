cmake_minimum_required(VERSION 3.16)

project(KernelBoy VERSION 0.0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(kernelboy
    src/main.cpp
    src/system.cpp
)

target_include_directories(kernelboy PRIVATE include)

target_compile_options(kernelboy PRIVATE
    -Wall
    -Wextra
)
