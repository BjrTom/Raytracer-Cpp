/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Triangle
*/

#include "Triangle3D.hpp"

namespace rt {
    bool Triangle3D::hits(const Ray3D &ray, Point &hPoint, int) const {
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

    Vector Triangle3D::getNormal(const Point &) const  {
        Vector edge1 = this->b - this->a;
        Vector edge2 = this->c - this->a;
        return edge1.cross(edge2).normalize();
    }

    void Triangle3D::transform(const Vector &translation)  {
        this->a += translation;
        this->b += translation;
        this->c += translation;
        this->origin += translation;
    }
}