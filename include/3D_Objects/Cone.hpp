/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Cone
*/

#pragma once

#include <cmath>
#include "Hittable.hpp"
#include "Ray.hpp"

namespace rt {
    class Cone: virtual public Hittable {
    public:
        Cone():
            Hittable(), radius(), height(), axis() {}
        Cone(const Point &origin, double radius, double height, const Color &color, const Vector &axis):
            Hittable(origin, color), radius(radius), height(height), axis(axis.normalize()) {}
        ~Cone() override {}

        void transform(const Vector &) override {}
        void rotate(const Vector &axis, double angle) override
        { this->axis = this->axis.rotate(axis, angle); }

        bool hits(const Ray &ray, Point &hitPoint, int racine) const override
        {
            double kBase = this->hitsBase(ray);
            double kSide = this->hitsSide(ray, racine);

            double kFinal = -1;
            if (kSide > 0) {
                kFinal = kSide;
            }
            if (kBase > 0 && (kFinal < 0 || kBase < kFinal)) {
                kFinal = kBase;
            }

            if (kFinal > 0) {
                hitPoint = ray.origin + ray.direction * kFinal;
                return true;
            }
            return false;
        }

        Vector getNormal(const Point &hPoint) const override
        {
            Vector v = hPoint - this->origin;
            double proj = v.dot(this->axis);

            if (std::abs(proj - height) < 1e-6)
                return this->axis;
            Vector toHit = hPoint - origin;
            double h = toHit.dot(this->axis);
            Vector ortho = toHit - axis * h;
            Vector tangent = ortho.normalize();
            Vector normal = (tangent * height - this->axis * radius).normalize();
            return normal;
        }

        double radius;
        double height;
        Vector axis;
    private:
        double hitsBase(const Ray &ray) const
        {
            double denom = ray.direction.dot(this->axis);
            if (std::abs(denom) <= 1e-6)
                return -1;

            Point base = origin + axis * height;
            double k = Vector(base - ray.origin).dot(axis) / denom;
            Point p = ray.origin + ray.direction * k;

            if (Vector(p - base).lengthSquared() <= radius * radius && k > 0)
                return k;
            return -1;
        }

        double hitsSide(const Ray &ray, int racine) const
        {
            Vector dist = ray.origin - this->origin;
            double ratio = (radius / height) * (radius / height);

            double dirAxis = ray.direction.dot(this->axis);
            double distAxis = dist.dot(this->axis);

            Vector dirProj = ray.direction - this->axis * dirAxis;
            Vector distProj = dist - this->axis * distAxis;

            double a = dirProj.dot(dirProj) - ratio * dirAxis * dirAxis;
            double b = 2 * (dirProj.dot(distProj) - ratio * dirAxis * distAxis);
            double c = distProj.dot(distProj) - ratio * distAxis * distAxis;
            double delta = b * b - 4 * a * c;

            if (delta < 0)
                return -1;
            double sqrtDelta = std::sqrt(delta);
            double k = (-b + (racine == 1 ? sqrtDelta : -sqrtDelta)) / (2 * a);
            Point p = ray.origin + ray.direction * k;
            double h = Vector(p - origin).dot(this->axis);
            if (h >= 0 && h <= height && k > 0) {
                return k;
            }
            return -1;
        }
    };
}
