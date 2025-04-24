/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <iostream>

#include "Sphere.hpp"
#include "Rectangle3D.hpp"
#include "Camera.hpp"

int main()
{
    RayTracer::Sphere s(Math::Point3D(0, 0, 200), 100);
    RayTracer::Ray r({0,101,0}, {0,0,100});

    std::cout << s.hits(r) << std::endl;
    // RayTracer::Camera cam;
    // RayTracer::Sphere s(Math::Point3D(0, 0, 200), 200);

    // for (double y = 0; y < 10; y++)
    // {
    //     for (double x = 0; x < 20; x++)
    //     {
    //         double u = y / 1080;
    //         double v = x / 1920;
    //         RayTracer ::Ray r = cam.ray(u, v);
    //         if (s.hits(r))
    //         {
    //             std::cout << ".";
    //         }
    //         else
    //         {
    //             std::cout << " ";
    //             // something else
    //         }
    //     }
    //     std::cout << std::endl;
    // }
    // std::cout << std::endl;
}
