cmake_minimum_required(VERSION 4.3.1)
project(OGLR VERSION 0.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenGL package. Library is "GL"
find_package(OpenGL REQUIRED)

# GLM OpenGL Math package
find_package(glm REQUIRED)


# ------ My GLFW based window library ------
find_package(glfw3 3.3 REQUIRED)

add_library(GLFWWindow window/GLFWWindow.cpp)

target_include_directories(GLFWWindow PUBLIC window/include)

target_link_libraries(GLFWWindow PUBLIC glfw)


# ------ glad. OpenGL functions loader ------
# C/C++, OpenGL, gl 4.6, core 
add_library(glad external/glad/src/glad.c)

target_include_directories(glad PUBLIC external/glad/include)


# ------ OGLR. Main renderer library ------
add_library(OGLR OGLR/renderer.cpp OGLR/engine.cpp)
target_sources(OGLR PRIVATE OGLR/mesh.cpp)
target_sources(OGLR PRIVATE OGLR/shaders.cpp)
target_sources(OGLR PRIVATE OGLR/shaderManager.cpp)
target_sources(OGLR PRIVATE OGLR/object.cpp)
target_sources(OGLR PRIVATE OGLR/drawContext.cpp)

target_include_directories(OGLR PUBLIC OGLR/include)

target_link_libraries(OGLR PUBLIC OpenGL::GL)
target_link_libraries(OGLR PUBLIC glad)
target_link_libraries(OGLR PUBLIC GLFWWindow)
target_link_libraries(OGLR PUBLIC glm::glm)


# ------ General Sandbox ------
# Literally just an executable to create Renderer instance 
# and run some arbitrary whatever code i need to see that it works
add_executable(generalSandbox sandbox/generalOGLRSandbox/main.cpp)

target_link_libraries(generalSandbox PRIVATE OGLR)
target_link_libraries(generalSandbox PRIVATE GLFWWindow)

target_compile_definitions(generalSandbox PRIVATE
    SHADERS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)