cmake_minimum_required(VERSION 3.5)

project(Raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/3D_Objects
    ${PROJECT_SOURCE_DIR}/include/2D_Objects
    ${PROJECT_SOURCE_DIR}/include/Lights
    ${PROJECT_SOURCE_DIR}/include/Attributes
    ${PROJECT_SOURCE_DIR}/include/Design_Patterns
    )

set(SRC
    src/Main.cpp
    src/RayTracer.cpp
    src/PrimitiveFactory.cpp
    src/LightFactory.cpp
    src/RayConfig.cpp
    src/LightSource.cpp
)

add_compile_options(-Wall -Wextra -Werror)

add_executable(raytracer ${SRC})

target_link_libraries(raytracer config++)
