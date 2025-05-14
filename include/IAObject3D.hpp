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
        virtual void translate(const Vector &translation) = 0;
        virtual void transform(const Vector &transformation) = 0;
        virtual void rotate(const Vector &axis, double angle) = 0;

        virtual Color getColor() const = 0;
        virtual Point getOrigin() const = 0;
        virtual void setOrigin(const Point &point) = 0;
        virtual void setColor(const Color &color) = 0;
    };

    class AObject3D: virtual public IObject3D {
    protected:
        AObject3D(): origin(Point()), color(0, 0, 0) {}
        AObject3D(const Point &origin, const Color &color = {0, 0, 0}):
            origin(origin), color(color) {}
        ~AObject3D() override {}

        Point origin;
        Color color;
        // Point center;

    public:
        void translate(const Vector &var) override { this->origin += var; }
        Point getOrigin() const { return this->origin; }
        Color getColor() const { return this->color; }
        void setOrigin(const Point &point) { this->origin = point; }
        void setColor(const Color &color) { this->color = color; }  
    };
}
