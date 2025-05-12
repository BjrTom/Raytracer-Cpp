/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "IAObject3D.cuh"
#include "Ray3D.cuh"

namespace rt
{
    class Hittable: public AObject3D {
    public:
        Hittable(): AObject3D() {}
        Hittable(const Point &origin, const Color &color): AObject3D(origin, color) {}
        virtual ~Hittable() = default;

        // __device__ bool hits(Ray3D ray, Point hPoint, int racine) const;
        // __device__ Vector getNormal(const Point &hPoint) const;
    };
}
