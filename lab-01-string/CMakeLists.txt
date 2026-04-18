cmake_minimum_required(VERSION 3.10)
project(lab_01_string_standalone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(StringLib STATIC
  string.cpp
)

target_include_directories(StringLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_options(StringLib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(StringDemo main.cpp)
target_link_libraries(StringDemo PRIVATE StringLib)
