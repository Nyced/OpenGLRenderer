cmake_minimum_required(VERSION 4.3.1)
project(OGLR VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenGL package. Library is "GL"
find_package(OpenGL REQUIRED)




# ------ My GLFW based window library ------
find_package(glfw3 3.3 REQUIRED)

add_library(GLFWWindow window/GLFWWindow.cpp)

target_include_directories(GLFWWindow PUBLIC window/include)

target_link_libraries(GLFWWindow PRIVATE glfw)