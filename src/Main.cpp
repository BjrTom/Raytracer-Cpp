/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <iostream>

#include "Shpere.hpp"
#include "Rectangle3D.hpp"

int main(int , char **)
{
    // RayTracer::Shpere sphere(Math::Point3D(0, 0, 100), 10);
    // RayTracer::Ray ray(Math::Point3D(0, 10, -10), Math::Vector3D(0, 0, 10));

    // std::cout << sphere.hits(ray) << std::endl;

    Rectangle3D rect(Math::Point3D(), Math::Vector3D(0,1920,0), Math::Vector3D(1080,0,0));

    auto at = rect.pointAt(0.5, 0.5);
    std::cout << at.x << "," << at.y << "," << at.z << std::endl;
    return 0;
}
