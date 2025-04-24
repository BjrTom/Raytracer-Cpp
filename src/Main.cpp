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
#include "Rectangle3D.hpp"

int main()
{
    RayTracer::Sphere s(Math::Point3D(0, 0, 20), 5);
    Rectangle3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    Math::Point3D origin;

    RayTracer::Camera cam(origin, rec);
    // RayTracer::Ray rayon = cam.ray(0.8, 0.8);
    // std::cout << rayon.direction.x << ", " << rayon.direction.y << ", " << rayon.direction.z << std::endl;
    for (double y = 0; y < 1; y += 0.025) {
        for (double x = 0; x < 1; x += 0.025) {
            if (s.hits(cam.ray(x, y))) {
                std::cout << "..";
            } else {
                std::cout << "  ";
            }
        }
        std::cout << std::endl;
    }
}
