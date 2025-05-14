/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Triangle
*/

#pragma once

#include "Hittable.cuh"
#include "Ray3D.cuh"

namespace rt {
    class Triangle3D: public Hittable {
    public:
        Triangle3D(): Hittable(), a(Point()), b(Point()), c(Point()) {}
        Triangle3D(const Point &a, const Point &b, const Point &c, const Color &color):
            Hittable(a, color), a(a), b(b), c(c) {}

        __device__ bool hits(const Ray3D &ray, Point &hPoint, int) const {
            const double EPSILON = 1e-8;
            Vector edge1 = this->b - this->a;
            Vector edge2 = this->c - this->a;
            Vector h = ray.direction.cross(edge2);
            double det = edge1.dot(h);

            if (det > -EPSILON && det < EPSILON) return false;
            double inv_det = 1.0 / det;
            Vector s = ray.origin - a;
            double u = inv_det * s.dot(h);

            if (u < 0.0 || u > 1.0) return false;
            Vector q = s.cross(edge1);
            double v = inv_det * ray.direction.dot(q);

            if (v < 0.0 || u + v > 1.0) return false;
            double t = inv_det * edge2.dot(q);

            if (t > EPSILON)
                hPoint = ray.origin + ray.direction * t;
            return (t > EPSILON);
        }

        __device__ Vector getNormal(const Point &) const  {
            Vector edge1 = this->b - this->a;
            Vector edge2 = this->c - this->a;
            return edge1.cross(edge2).normalize();
        }

        __device__ __host__ void transform(const Vector &translation)  {
            a += translation;
            b += translation;
            c += translation;
            origin += translation;
        }

        __device__ __host__ void rotate(const Vector &) {}

    private:
        Point a, b, c;
    };
}
