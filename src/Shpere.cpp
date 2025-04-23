/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#include <cmath>
#include <iostream>

#include "Shpere.hpp"

#define ARBITRARY_VALUE 4096
#define K (this->radius / ARBITRARY_VALUE)

// Math::Point3D parametricRay(RayTracer::Ray &ray, double resolvant)
// {
//     return ray.origin + ray.direction * resolvant;
// }

double discriminant(const double &a, const double &b, const double &c)
{
    return std::pow(b, 2) - 4 * a * c;
}

bool RayTracer::Shpere::hits(Ray const &ray) const
{
    Math::Vector3D N = this->center - ray.origin;

    double a = ray.direction.dot(ray.direction);
    double b = ray.direction.dot(N) * 2;
    double c = N.dot(N) - this->radius * this->radius;

    if (discriminant(a, b, c) >= 0)
        return true;
    return false;

    /* GEOMETRIC */
    // float t0, t1;
    // Math::Vector3D L = center - ray.origin;
    // float tca = L.dot(ray.direction);
    // // if (tca < 0) return false;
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
    //     Math::Point3D P = parametricRay(ray, k);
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
}
