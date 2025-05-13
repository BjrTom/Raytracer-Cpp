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

#define ERROR_MARGIN 0.1

namespace rt
{
    typedef struct scene {
        const Sphere3D *objs;
        const LightSource *lights;
        const Camera &cam;
        size_t objSize;
        size_t lightSize;
    } Scene;

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start);
}
