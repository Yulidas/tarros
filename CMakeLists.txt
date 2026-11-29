
cmake_minimum_required(VERSION 3.22)

project(Tarros VERSION 0.1.0 LANGUAGES C CXX)

# C language configuration
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++ language configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Security core library
add_library(tarros_core STATIC src/core/core.c)

target_include_directories(tarros_core PUBLIC include)

# Main application
add_executable(tarros src/main.cpp)

target_link_libraries(tarros PRIVATE tarros_core)

# Basic testing
enable_testing()

add_test(NAME tarros_smoke COMMAND tarros)
