/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Triangle
*/

#pragma once

#include "Hittable.hpp"
#include "Ray3D.hpp"
#include <optional>

namespace rt {
    class Triangle3D : public Hittable {
    public:
        Triangle3D(const Point &a, const Point &b, const Point &c, const Color &color)
            : Hittable(a, color), a(a), b(b), c(c) {}
        Triangle3D(const Triangle3D &triangle)
            : Hittable(triangle.a, triangle.color), a(triangle.a), b(triangle.b), c(triangle.c) {}

        ~Triangle3D() override = default;

    bool hits(const Ray3D &ray, Point &hPoint, int) const 
    {
        const double EPSILON = 1e-8;
        Vector edge1 = this->b - this->a;
        Vector edge2 = this->c - this->a;

        Vector h = ray.direction.cross(edge2);
        double det = edge1.dot(h);

        if (det > -EPSILON && det < EPSILON)
            return false;

        double inv_det = 1.0 / det;
        Vector s = ray.getOrigin() - a;
        double u = inv_det * s.dot(h);

        if (u < 0.0 || u > 1.0)
            return false;

        Vector q = s.cross(edge1);
        double v = inv_det * ray.direction.dot(q);

        if (v < 0.0 || u + v > 1.0)
            return false;

        double t = inv_det * edge2.dot(q);
        if (t > EPSILON) {
            hPoint = ray.getOrigin() + ray.direction * t;
            return true;
        }

        return false;
    }

    Vector getNormal(const Point &) const  
    {
        Vector edge1 = this->b - this->a;
        Vector edge2 = this->c - this->a;
        return edge1.cross(edge2).normalize();
    }

    void transform(const Vector &translation)  
    {
        this->a += translation;
        this->b += translation;
        this->c += translation;
        this->origin = this->a;
    }

    Point center() const
    { return (this->a + this->b + this->c) / 3.0; }

    void rotate(const Vector &axis, double angle) 
    {
        Point center = this->center();

        this->a = this->a.rotate(center, axis, angle);
        this->b = this->b.rotate(center, axis, angle);
        this->c = this->c.rotate(center, axis, angle);
        this->origin = this->a;
    }

    private:
        Point a, b, c;
    };
}
