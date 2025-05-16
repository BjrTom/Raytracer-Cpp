cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CUDA)

set(CMAKE_CUDA_ARCHITECTURES "native")
set(CMAKE_CUDA_STANDARD 20)

set(CMAKE_CUDA_SEPARABLE_COMPILATION ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SRC_CUDA
    src/Main.cu
    src/RayConfig.cu
    src/PixelCompute.cu
)

set_source_files_properties(${SRC_CUDA} PROPERTIES COMPILE_OPTIONS "--expt-relaxed-constexpr")

add_compile_options(-Wall -Wextra -O3)

add_executable(raytracer ${SRC_CUDA})

target_link_libraries(raytracer PRIVATE config++ sfml-system sfml-graphics sfml-window)
