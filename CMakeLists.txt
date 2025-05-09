cmake_minimum_required(VERSION 3.5)
project(Raytracer LANGUAGES CXX CUDA)

set(CMAKE_CUDA_ARCHITECTURES "native")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CUDA_STANDARD 20)

set(CMAKE_CUDA_SEPARABLE_COMPILATION ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    src/RayTracer.cu
    src/Sphere3D.cu
)

add_executable(raytracer ${SOURCES})
