cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CXX CUDA)

set(CMAKE_CUDA_ARCHITECTURES "native")
set(CMAKE_CXX_STANDARD 20)

set(OUTPUT_FILE_NAME raytracer)

include_directories(${PROJECT_SOURCE_DIR}/include)
# include_directories(${PROJECT_SOURCE_DIR}/src)

set(SRC
    src/Sphere3D.cu
    src/RayTracer.cu
)

add_compile_options(-W -Wall -Wextra)

add_executable(${OUTPUT_FILE_NAME} ${SRC})
