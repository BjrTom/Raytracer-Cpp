/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "IAObject3D.hpp"

namespace rt
{
    class Hittable: public AObject3D {
    public:
        Hittable(): AObject3D() {}
        Hittable(const Point &origin, const Color &color):
            AObject3D(origin, color) {}
        virtual ~Hittable() = default;

        virtual bool hits(const Ray &ray, Point &hPoint, int racine) const = 0;
        virtual Vector getNormal(const Point &hPoint) const = 0;
    };
}
