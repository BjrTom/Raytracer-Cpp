/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#include <exception>
#include <iostream>
#include <sstream>

#include "Rectangle3D.hpp"
#include "Camera.hpp"

#include "RayConfig.hpp"

RayConfig::RayConfig(const std::string &filename): _filename(filename)
{
    try {
        this->_cfg.readFile(filename);
    } catch(const libconfig::FileIOException &fioex) {
        throw FileError("I/O error while reading file: " + filename);
    } catch(const libconfig::ParseException &pex) {
        throw FileError("Parse error at " + std::string(pex.getFile()) + ":"
            + std::to_string(pex.getLine()) + " - " + pex.getError());
    }
}

std::vector<rt::Sphere> RayConfig::readSpheres(void)
{
    const libconfig::Setting &spheres = _cfg.getRoot()["Objects"]["Spheres"];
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


