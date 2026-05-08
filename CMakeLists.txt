cmake_minimum_required(VERSION 3.26)

project(cmake_test VERSION 1.0.0)

cmake_policy(SET CMP0072 NEW)


find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include_directories(headers)

add_executable(
    cmake_test
    src/triangleMesh.cpp
    src/glad.c
    src/main.cpp
    src/material.cpp
    src/stb_image.cpp
    src/linear_algebras.cpp
)

target_link_libraries(
    cmake_test
    OpenGL::GL
    glfw

)