cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

set(OUTPUT_FILE_NAME raytracer)

include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/src)

set(SRC
    src/Vector3D.cpp
    src/Sphere.cpp
    src/Rectangle3D.cpp
    src/Point3D.cpp
    src/Main.cpp
)

set(HEADER
    include/Camera.hpp
    include/IAObject3D.hpp
    include/Ray.hpp
    include/Point3D.hpp
    include/Rectangle3D.hpp
    include/Sphere.hpp
    include/Vector3D.hpp
)

add_compile_options(-std=c++20 -Wall -Wextra -Werror)

add_executable(${OUTPUT_FILE_NAME} ${SRC} ${HEADER})
