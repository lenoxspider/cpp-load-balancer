cmake_minimum_required(VERSION 3.16)
project(cpp_load_balancer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(load-balancer
    src/main.cpp
    src/server.cpp
    src/load_balancer.cpp
)

target_include_directories(load-balancer PRIVATE include)

