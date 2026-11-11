cmake_minimum_required(VERSION 4.3.1)
project(OGLR VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenGL package. Library is "GL"
find_package(OpenGL REQUIRED)



# ------ OGLR. Main renderer library ------
add_library(OGLR OGLR/rendererEngine.cpp)

target_include_directories(OGLR PUBLIC OGLR/include)

target_link_libraries(OGLR PRIVATE OpenGL::GL)