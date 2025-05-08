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
    this->_cfg.setOption(libconfig::Config::OptionAutoConvert, true);
}

// Reads rt::Color if possible
bool readColor(const libconfig::Setting &color, rt::Color &dest)
{
    if (!( color.lookupValue("r", dest.r)
        && color.lookupValue("g", dest.g)
        && color.lookupValue("b", dest.b)))
        return false;
    return true;
}

std::vector<rt::Sphere3D> RayConfig::readSpheres(void)
{
    std::vector<rt::Sphere3D> sphereVector;
    const libconfig::Setting &spheres = _cfg.getRoot()["primitives"]["spheres"];

    for(int i = 0; i < spheres.getLength(); ++i) {
        const libconfig::Setting &sphere = spheres[i];
        double x, y, z, r;
        rt::Color c({0, 0, 0});

        if (!( sphere.lookupValue("x", x) && sphere.lookupValue("y", y)
            && sphere.lookupValue("z", z) && sphere.lookupValue("r", r)))
            throw ParseError("Missing position values for sphere nb." + std::to_string(i));
        if (!readColor(sphere["color"], c))
            throw ParseError("Missing or invalid color values for sphere nb." + std::to_string(i));
        sphereVector.push_back(rt::Sphere3D({x, y, z}, r, c));
    }
    return sphereVector;
}
