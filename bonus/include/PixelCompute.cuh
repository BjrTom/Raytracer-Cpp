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
#include "Sphere3D.cuh"
#include "Triangle3D.cuh"
#include "Plane.cuh"

namespace rt
{
    typedef struct scene {
        const Sphere3D *spheres;
        const Plane *planes;
        const Triangle3D *triangles;
        const LightSource *lights;
        const Camera &cam;
        size_t sphereSize;
        size_t planeSize;
        size_t triangleSize;
        size_t lightSize;
    } Scene;

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start);
}
