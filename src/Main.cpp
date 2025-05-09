/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>
#include <cmath>

#include "Camera.hpp"
#include "Point.hpp"
#include "Vector.hpp"
#include "Ray3D.hpp"
#include "Sphere3D.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"

namespace rt
{
    void print()
    {
        Sphere3D s({0, 0, -100}, 20, Color(255, 0, 0));
        Screen3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
        Point origin;
        Camera cam(origin, rec);
        LightSource light({0, 50, 50}, Color(255, 255, 255), 1);
        float ambiant_light = 0.3;

        std::cout << "P3" << std::endl << "2000 2000" << std::endl << "255" << std::endl;
        for (double y = 0; y < 1; y += 0.0005) {
            for (double x = 0; x < 1; x += 0.0005) {
                Point hpoint = s.hits(cam.ray(x, y), 1);
                Color color = hpoint.isZero() ? Color(0, 0, 0) : s.color;
                if (not hpoint.isZero()) {
                    Vector shadowVec = light.origin - hpoint;
                    Ray3D shadowRay(hpoint, shadowVec);
                    Point lightHPoint = s.hits(shadowRay, 1);
                    if (std::round(hpoint.x) == std::round(lightHPoint.x) && std::round(hpoint.y) == std::round(lightHPoint.y) && std::round(hpoint.z) == std::round(lightHPoint.z))
                        color *= light.brightness;
                    else
                        color *= ambiant_light;
                }
                std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
            }
        }
    }
}

int main()
{
    rt::print();
    return 0;
}
