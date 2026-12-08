cmake_minimum_required(VERSION 3.15)

project(app LANGUAGES CXX)

add_executable(app main.cpp)
target_compile_definitions(app PRIVATE cxx_std_17)
