/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** cylinder
*/

#pragma once

#include "Hittable.hpp"
#include "Ray.hpp"

namespace rt {
    class Cylinder: virtual public Hittable {
    public:
        Cylinder():
            Hittable(), radius(), height(), axis() {}
        Cylinder(const Point &origin, double radius, double height, const Color &color, const Vector &axis):
            Hittable(origin, color), radius(radius), height(height), axis(axis.normalize()) {}
        ~Cylinder() override {}

        void transform(const Vector &) override {}
        void rotate(const Vector &axis, double angle) override
        { this->axis = this->axis.rotate(axis, angle); }

        bool hits(const Ray &ray, Point &hitPoint, int racine) const override
        {
            double kSide = this->hitsSide(ray, racine);
            double kBot = this->hitsCap(ray, this->origin);
            double kTop = this->hitsCap(ray, this->origin + this->axis * height);

            double kFinal = -1;
            if (kSide > 0)
                kFinal = kSide;
            if (kBot > 0 && (kFinal < 0 || kBot < kFinal))
                kFinal = kBot;
            if (kTop > 0 && (kFinal < 0 || kTop < kFinal))
                kFinal = kTop;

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

            if (std::abs(proj) < 1e-6)
                return axis * -1;
            if (std::abs(proj - height) < 1e-6)
                return axis;
            Vector radial = v - axis * proj;
            return radial.normalize();
        }

        double radius;
        double height;
        Vector axis;

        private:
            double hitsSide(const Ray &ray, int racine) const
            {
                Vector distance = ray.origin - this->origin;
                Vector dirProj = ray.direction - this->axis * ray.direction.dot(this->axis);
                Vector distProj = distance - this->axis * distance.dot(this->axis);

                double a = dirProj.dot(dirProj);
                double b = 2 * dirProj.dot(distProj);
                double c = distProj.dot(distProj) - radius * radius;
                double delta = std::pow(b, 2) - 4 * a * c;

                if (delta >= 0) {
                    double sqrtDelta = std::sqrt(delta);
                    double k = (-b + (racine == 1 ? sqrtDelta : -sqrtDelta)) / (2 * a);
                    Point p = ray.origin + ray.direction * k;
                    double h = Vector(p - origin).dot(this->axis);
                    if (h >= 0 && h <= height) {
                        return k;
                    }
                }
                return -1;
            }

            double hitsCap(const Ray &ray, const Point &origin) const
            {
                double denom = ray.direction.dot(this->axis);

                if (std::abs(denom) > 0) {
                    double k = Vector(origin - ray.origin).dot(this->axis) / denom;
                    Point p = ray.origin + ray.direction * k;
                    if (Vector(p - origin).lengthSquared() <= radius * radius && k > 0)
                        return k;
                }
                return -1;
            }
    };
}
