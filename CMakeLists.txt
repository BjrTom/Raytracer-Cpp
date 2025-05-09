cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

set(OUTPUT_FILE_NAME raytracer)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SRC
    src/Sphere3D.cpp
    src/IAObject.cpp
    src/Main.cpp
)

add_compile_options(-Wall -Wextra -Werror)

add_executable(${OUTPUT_FILE_NAME} ${SRC})
