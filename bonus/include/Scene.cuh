/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#pragma once

#include "Sphere.cuh"
#include "Plane.cuh"
#include "Triangle.cuh"
#include "Rectangle.cuh"
#include "Cylinder.cuh"
#include "Cone.cuh"
#include "PointLight.cuh"
#include "DirectionalLight.cuh"
#include "AmbientLight.cuh"
#include "Camera.cuh"

namespace rt
{
    struct Scene {
        Sphere *spheres;
        Plane *planes;
        Triangle *triangles;
        Rectangle *rectangles;
        Cylinder *cylinders;
        Cone *cones;
        PointLight *points;
        DirectionalLight *directionals;
        AmbientLight &ambient;
        Camera &cam;
        size_t &start;
        size_t sphereSize;
        size_t planeSize;
        size_t triangleSize;
        size_t rectangleSize;
        size_t cylinderSize;
        size_t coneSize;
        size_t pointSize;
        size_t directionalSize;
    };

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start);
}
