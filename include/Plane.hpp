/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#pragma once

#include "Hittable.hpp"
#include "Vector.hpp"

namespace rt
{
    class Plane final : virtual public Hittable {
    public:
        Plane(const Color &color, const Vector &normal, const Point &origin):
            Hittable(origin, color), normal(normal) {}
        ~Plane() override = default;

        bool hits(const Ray3D &ray, Point &hPoint, int) const override;
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        Vector getNormal(const Point &lightOrigin) const override
        {
            if ((Vector(this->origin + this->normal) - lightOrigin).length() > (Vector(this->origin) - lightOrigin).length())
                return this->normal * -1; 
            else 
                return this->normal; 
        }

    private:
        Vector normal;
    };
}
