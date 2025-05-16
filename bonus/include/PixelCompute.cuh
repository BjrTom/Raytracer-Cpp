/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#pragma once

#include "RayConfig.cuh"

namespace rt
{
    typedef struct {
        Sphere *spheres;
        Plane *planes;
        Triangle *triangles;
        Cylinder *cylinders;
        Cone *cones;
        LightSource *lights;
        Camera &cam;
        size_t &start;
        size_t sphereSize;
        size_t planeSize;
        size_t triangleSize;
        size_t cylinderSize;
        size_t coneSize;
        size_t lightSize;
    } scene;

    __global__ void PixelCompute(const scene &scene, u_int8_t *array, size_t &start);
}
