/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>

#include <libconfig.h++>
#include <exception>
#include <vector>

#include "Sphere.hpp"
#include "Rectangle3D.hpp"
#include "Camera.hpp"
#include "Rectangle3D.hpp"

std::vector<rt::Sphere> readSpheres(libconfig::Setting const &root)
{
    const libconfig::Setting &spheres = root["Objects"]["Spheres"];
    int count = spheres.getLength();
    std::vector<rt::Sphere> sphereVector;

    std::cout << "Spherenb :" << count << std::endl;
    for(int i = 0; i < count; ++i)
    {
        const libconfig::Setting &sphere = spheres[i];
        rt::Sphere s(rt::Point3D(0, 0, 0), 0);

        if (!( sphere.lookupValue("radius", s.radius)
            && sphere.lookupValue("x", s.center.x)
            && sphere.lookupValue("y", s.center.y)
            && sphere.lookupValue("z", s.center.z))) {
                std::cout << "no coord or radius" << std::endl;
            continue;
            }
        if (!( sphere.lookupValue("r", s.color.r)
            && sphere.lookupValue("g", s.color.g)
            && sphere.lookupValue("b", s.color.b)))
            continue;
        if (!sphere.lookupValue("a", s.color.a))
            s.color.a = 255;
        sphereVector.push_back(s);
    }
    return sphereVector;
}

int readFile(const std::string &filename)
{
    libconfig::Config cfg;

    try
    { cfg.readFile(filename); }
    catch(const libconfig::FileIOException &fioex)
    {
        std::cerr << "I/O error while reading file." << std::endl;
        return(EXIT_FAILURE);
    }
    catch(const libconfig::ParseException &pex)
    {
        std::cerr << "Parse error at " << pex.getFile() << ":" << pex.getLine()
                << " - " << pex.getError() << std::endl;
        return(EXIT_FAILURE);
    }
    libconfig::Setting &root = cfg.getRoot();
    auto sv = readSpheres(root);
    std::cout << "got " << sv.size() << " spheres :" << std::endl;
    for (auto s : sv) {
        std::cout << "at " << s.center.x << " " << s.center.y << " " << s.center.z
        << " with a radius of " << s.radius
        << std::endl;
    }
    return 0;
}

int main()
{
    readFile("misc/config.cfg");
    return 0;

    rt::Sphere s(rt::Point3D(0, 0, 70), 5, (rt::Color){255, 0, 0});

    rt::Rectangle3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    rt::Point3D origin;
    rt::Camera cam(origin, rec);

    for (double y = 0; y < 1; y += 0.025) {
        for (double x = 0; x < 1; x += 0.025) {
            rt::Color color = s.hits(cam.ray(x, y)) ? s.color : rt::Color({0,0,0});
            std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
        }
    }
}
