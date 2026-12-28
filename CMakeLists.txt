cmake_minimum_required(VERSION 3.16)
project(GradientDescentProject)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)
include_directories(extern/include)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)

add_executable(gradient_descent
    src/main.cpp
    src/Function.cpp
    src/IOminimum.cpp
    src/Minimum.cpp
    src/Plotter.cpp
)

target_compile_options(gradient_descent PRIVATE -O2 -Wall -Wextra)
target_link_libraries(gradient_descent PRIVATE glfw OpenGL::GL)
