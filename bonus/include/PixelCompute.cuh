/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#pragma once

#include "Color.cuh"
#include "Light.cuh"
#include "Camera.cuh"
#include "Sphere.cuh"
#include "Triangle.cuh"
#include "Plane.cuh"

namespace rt
{
    typedef struct {
        const Sphere *spheres;
        const Plane *planes;
        const Triangle *triangles;
        const LightSource *lights;
        const Camera &cam;
        size_t sphereSize;
        size_t planeSize;
        size_t triangleSize;
        size_t lightSize;
    } scene;

    __global__ void PixelCompute(const scene &scene, u_int8_t *array, size_t &start);
}
