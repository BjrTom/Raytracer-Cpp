/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Ray3D.cuh"
#include "IAObject3D.cuh"

namespace rt
{
    class Hittable: public AObject3D {
    protected:
        Hittable(): AObject3D() {}
        Hittable(const Point &origin, const Color &color):
            AObject3D(origin, color) {}

    public:
        __device__ bool hits(const Ray3D &ray, Point &hPoint, int racine) const {}
        __device__ Vector getNormal(const Point &hPoint) const {}
    };
}
