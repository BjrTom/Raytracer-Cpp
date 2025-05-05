/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>

#include "Sphere.hpp"
#include "Rectangle3D.hpp"
#include "Camera.hpp"
#include "Rectangle3D.hpp"

int main()
{
    rt::Sphere s(rt::Point3D(0, 0, 70), 5, (rt::Color){255, 0, 0});
    rt::Rectangle3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    rt::Point3D origin;
    rt::Camera cam(origin, rec);

    std::cout << "P3" << std::endl;
    std::cout << "40 40" << std::endl;
    std::cout << "255" << std::endl;
    for (double y = 0; y < 1; y += 0.025) {
        for (double x = 0; x < 1; x += 0.025) {
            rt::Color color = s.hits(cam.ray(x, y)) ? s.color : rt::Color({0,0,0});
            std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
        }
    }
}
