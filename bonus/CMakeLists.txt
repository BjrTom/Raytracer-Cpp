cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CUDA)

set(CMAKE_CUDA_ARCHITECTURES "native")
set(CMAKE_CUDA_STANDARD 20)

set(CMAKE_CUDA_SEPARABLE_COMPILATION ON)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/Lights
    ${PROJECT_SOURCE_DIR}/include/2D_Objects
    ${PROJECT_SOURCE_DIR}/include/3D_Objects
    ${PROJECT_SOURCE_DIR}/include/Design_Patterns
)

set(SRC_CUDA
    src/RayConfig.cu
    src/LightFactory.cu
    src/PrimitiveFactory.cu
    src/PixelCompute.cu
    src/Main.cu
)

set_source_files_properties(${SRC_CUDA} PROPERTIES COMPILE_OPTIONS "--expt-relaxed-constexpr")

add_compile_options(-Wall -Wextra -O3)

add_executable(raytracer ${SRC_CUDA})

target_link_libraries(raytracer PRIVATE config++ sfml-system sfml-graphics sfml-window)
