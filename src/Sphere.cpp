/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#include <cmath>
#include <iostream>

#include "Sphere.hpp"

namespace rt
{
    double discriminant(const double &a, const double &b, const double &c)
    {
        return std::pow(b, 2) - 4 * a * c;
    }

    double racinesPos(const double &a, const double &b, const double &c)
    {
        double delta = discriminant(a, b, c);
        //double x = (-b - std::sqrt(delta)) / (2.0 * a);
        double x = (-b + std::sqrt(delta)) / (2 * a);

        return x;
    }

    double racinesNeg(const double &a, const double &b, const double &c)
    {
        double delta = discriminant(a, b, c);
        double x = (-b - std::sqrt(delta)) / (2.0 * a);
        //double x = (-b + std::sqrt(delta)) / (2 * a);

        return x;
    }

    Point3D Sphere::hits(Ray const &ray, int racine) const
    {
        Vector3D N = this->center - ray.origin;

        double a = ray.direction.dot(ray.direction);
        double b = ray.direction.dot(N) * 2;
        double c = N.dot(N) - this->radius * this->radius;

        double delta = discriminant(a, b, c);
        double k = racine == 1 ? racinesPos(a, b, c) : racinesNeg(a, b, c);

        // if (delta >= 0) {
        //     Point3D testPos = Point3D(ray.origin + ray.direction * k);
        //     std::cerr << testPos.x << ", " << testPos.z * -1 << ", " << testPos.y << std::endl;
        //     Point3D testNeg = Point3D(ray.origin + ray.direction * kNeg);
        //     std::cerr << testNeg.x << ", " << testNeg.z * -1 << ", " << testNeg.y << std::endl;
        // }
        if (delta >= 0)
            return Point3D(ray.origin + (ray.direction * k));
        return Point3D(0, 0, 0);
    }
} // namespace rt

    /* GEOMETRIC */
    // float t0, t1;
    // rt::Vector3D L = center - ray.origin;
    // float tca = L.dot(ray.direction);
    // if (tca < 0) return false;
    // float d2 = L.dot(L) - tca * tca;
    // if (d2 > radius * radius) return false;
    // float thc = std::sqrt(radius * radius - d2);
    // t0 = tca - thc;
    // t1 = tca + thc;
    // std::cout << "L : " << L.x << ", " << L.y << ", " << L.z << std::endl;
    // std::cout << "t0 : " << t0 << std::endl << "t1 : " << t1 << std::endl;
    // std::cout << "tca : " << tca << std::endl << "thc : " << t1 << std::endl;


    /* APPROXIMATION */
    // for (double k = K; k < this->radius; k += K) {
    //     rt::Point3D P = parametricRay(ray, k);
    //     if (P.x * (k * k) + P.y * k + P.z == 0) {
    //         std::cout << "collision" << std::endl;
    //         return true;
    //     } else {
    //         std::cout << "first got : " << P.x * (k * k) + P.y * k + P.z << std::endl;
    //     }
    //     if (P.x * P.x + P.y * P.y + P.z * P.z == std::pow(this->radius, 2)) {
    //         std::cout << "collision" << std::endl;
    //         return true;
    //     } else {
    //         std::cout << "second got : " << P.x * P.x + P.y * P.y + P.z * P.z << std::endl;
    //     }
    // }
    // return false;
