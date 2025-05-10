/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#pragma once

#include "Point.hpp"
#include "Vector.hpp"
#include "Color.hpp"

namespace rt
{
    class Ray3D;

    class IObject3D {
    public:
        virtual ~IObject3D() = default;
        virtual bool hits(const Ray3D &ray, Point &hPoint, int racine) const = 0;
        virtual void translate(const Vector &translation) = 0;
        virtual void transform(const Vector &transformation) = 0;
        virtual void rotate(const Vector &rotation) = 0;
        virtual Color getColor() = 0;
        virtual Point getOrigin() = 0;
    };

    class AObject3D: virtual public IObject3D {
    protected:
        AObject3D(): origin(Point()), color(0, 0, 0) {}
        AObject3D(const Point &origin, const Color &color = {0, 0, 0}):
            origin(origin), color(color) {}
        ~AObject3D() override {}
    public:
        void translate(const Vector &var) override { this->origin += var; }
        Color getColor() { return this->color; }  
        Point getOrigin() { return this->origin; }

        Point origin;
        Color color;
    };
}
