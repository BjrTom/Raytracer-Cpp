/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "IAObject3D.cuh"

namespace rt
{
    class Hittable: virtual public AObject3D {
    public:
        Hittable(const Point &origin, const Color &color):
            AObject3D(origin, color) {}
        virtual ~Hittable() = default;

        virtual __device__ bool hits(const Ray3D &ray, Point &hPoint, int racine) const = 0;
        virtual __device__ Vector getNormal(const Point &hPoint) const = 0;
    };
}
