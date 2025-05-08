/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>

#include "Camera.hpp"
#include "Point.hpp"
#include "Vector.hpp"
#include "Ray3D.hpp"
#include "Sphere3D.hpp"
#include "Rectangle3D.hpp"

#include "RayConfig.hpp"

namespace rt
{
    void print()
    {
        Sphere3D s({0, 0, 70}, 5, Color{255, 0, 0});
        Screen3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
        Point origin;
        Camera cam(origin, rec);

        std::cout << "P3" << std::endl;
        std::cout << "40 40" << std::endl;
        std::cout << "255" << std::endl;
        for (double y = 0; y < 1; y += 0.025) {
            for (double x = 0; x < 1; x += 0.025) {
                Color color = s.hits(cam.ray(x, y)) ? s.color : Color({0,0,0});
                std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
            }
        }
    }
}

int main()
{
    RayConfig rconf("misc/realconfig.cfg");
    try {
        auto sp = rconf.readSpheres();
        for (auto i: sp)
        std::cout << "Sphere " << i.origin.x << " " << i.origin.y << " " << i.origin.z << " of radius " << i.radius << std::endl;
    } catch (libconfig::SettingNotFoundException &e) {
        std::cout << "No spheres" << e.what() << std::endl;
    }
    // for (auto i: sp) {
    //     std::cout << "sphere : " <<  i.origin.x << " " << i.origin.y << " " << i.origin.z << " " << i.radius << std::endl;
    // }
    // rt::print();
    return 0;
}
