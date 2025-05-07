/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>
#include <cmath>

#include "Sphere.hpp"
#include "Rectangle3D.hpp"
#include "Camera.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"

int main()
{
    rt::Sphere s(rt::Point3D(0, 0, -100), 20, (rt::Color){255, 0, 0});
    rt::Rectangle3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    rt::Point3D origin;
    rt::Camera cam(origin, rec);
    rt::LightSource light(rt::Point3D(0, 50, 50), 1);
    float ambiant_light = 0.3;

    std::cout << "P3" << std::endl;
    std::cout << "40 40" << std::endl;
    std::cout << "255" << std::endl;
    for (double y = 0; y < 1; y += 0.025) {
        for (double x = 0; x < 1; x += 0.025) {
            rt::Point3D hpoint = s.hits(cam.ray(x, y), 1);
            rt::Color color = !hpoint.isZero() ? s.color : rt::Color({0,0,0});
            if (not hpoint.isZero()) {
                rt::Vector3D shadowVec = light.origin - hpoint;
                rt::Ray shadowRay(hpoint, shadowVec);
                std::cerr << "cam: cam.ray(x, y).origin: " << cam.ray(x, y).origin.x << ", " << cam.ray(x, y).origin.y << ", " << cam.ray(x, y).origin.z << std::endl;
                std::cerr << "cam: cam.ray(x, y).direction: " << cam.ray(x, y).direction.x << ", " << cam.ray(x, y).direction.y << ", " << cam.ray(x, y).direction.z << std::endl;
                std::cerr << "cam: hpoint: " << hpoint.x << ", " << hpoint.y << ", " << hpoint.z << std::endl;
                std::cerr << "cam: shadowVec " << shadowVec.x << ", " << shadowVec.y << ", " << shadowVec.z << std::endl;
                rt::Point3D lightHPoint = s.hits(shadowRay, 1);
                if (std::round(hpoint.x) == std::round(lightHPoint.x) && std::round(hpoint.y) == std::round(lightHPoint.y) && std::round(hpoint.z) == std::round(lightHPoint.z)) {
                    color *= light.brightness;
                } else {
                    color *= ambiant_light;
                    std::cerr << "light: hpoint: " << lightHPoint.x << ", " << lightHPoint.y << ", " << lightHPoint.z << std::endl;
                }
            }
            std::cout << (int)color[0] << " " << (int)color[1] << " " << (int)color[2] << std::endl;
        }
    }
}
