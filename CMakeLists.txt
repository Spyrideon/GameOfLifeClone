cmake_minimum_required(VERSION 3.20)
project(GameOfLifeClone)

set(CMAKE_CXX_STANDARD 17)

# --- GLFW: built from source so it matches whatever compiler CLion uses (MinGW here) ---
include(FetchContent)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        glfw
        URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(glfw)

# --- glad ---
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

add_executable(${PROJECT_NAME} src/main.cpp
        src/Shader.cpp
        src/Shader.h
        src/CellGrid.h
        src/CellGrid.cpp
        src/Camera.h
        src/Camera.cpp)

# glad and glfw targets provide their own include paths
target_link_libraries(${PROJECT_NAME} PRIVATE
        glad
        glfw
        opengl32      # Windows system OpenGL library
)
