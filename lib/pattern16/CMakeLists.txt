cmake_minimum_required(VERSION 3.5)
project(pattern16 CXX)
set(CMAKE_CXX_STANDARD 20)

add_library(pattern16 INTERFACE)
target_include_directories(pattern16 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")