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
        this->_cfg.readFile(filename.c_str());
    } catch(const libconfig::FileIOException &fioex) {
        throw FileError("I/O error while reading file: " + filename);
    } catch(const libconfig::ParseException &pex) {
        throw FileError("Parse error at " + std::string(pex.getFile()) + ":"
            + std::to_string(pex.getLine()) + " - " + pex.getError());
    }
    _cfg.setAutoConvert(true);
}

// Reads rt::Color if possible
bool lookupColor(const libconfig::Setting &color, rt::Color &dest)
{
    return (color.lookupValue("r", dest.r)
        && color.lookupValue("g", dest.g)
        && color.lookupValue("b", dest.b));
}

bool lookupVector(const libconfig::Setting &scope, rt::AObject &point)
{
    return (scope.lookupValue("x", point.x)
        && scope.lookupValue("y", point.y)
        && scope.lookupValue("z", point.z));
}

std::vector<rt::Sphere3D> RayConfig::readSpheres(void)
{
    std::vector<rt::Sphere3D> sphereVector;
    const libconfig::Setting &spheres = _cfg.getRoot()["primitives"]["spheres"];

    for(int i = 0; i < spheres.getLength(); ++i) {
        const libconfig::Setting &sphere = spheres[i];
        rt::Point pos;
        rt::Color color;
        double r;

        if (!( lookupVector(sphere, pos) && sphere.lookupValue("r", r)))
            throw ParseError("Missing position values for sphere nb." + std::to_string(i));
        if (!lookupColor(sphere["color"], color))
            throw ParseError("Missing or invalid color values for sphere nb." + std::to_string(i));
        sphereVector.push_back(rt::Sphere3D(pos, r, color));
    }
    return sphereVector;
}

/* Calcul FOV: F=A/tan(a) ou F = distance de l'origine, A = écran / 2 et a = fov / 2*/
rt::Camera RayConfig::readCamera(void)
{
    const libconfig::Setting &camera = _cfg.getRoot()["camera"];
    double width, height;
    rt::Point position;
    rt::Point rotation;
    double fov;

    if (!( lookupVector(camera["position"], position)))
        throw ParseError("Missing position values for camera.");
    if (!( camera["resolution"].lookupValue("width", width)
        && camera["resolution"].lookupValue("height", height)))
        throw ParseError("Missing resolution for camera.");
    if (!( camera.lookupValue("fieldOfView", fov)))
        throw ParseError("Missing FOV for camera.");
    if (!( lookupVector(camera["resolution"], rotation))) {}

    // std::cerr << "Camera screen will be put in " << position.x - (width / 2)
    //     << "/" << position.y - (height / 2) << " and origin will be at " <<
    //     (width / 2) / tan(((fov / 2) * M_PI) / 180) << " units from screen." << "\n A:" << (width / 2) <<
    //     ", a:" << (fov / 2) << std::endl;
    return rt::Camera(
        rt::Point(position.x, position.y, position.z - ((width / 2) / tan(((fov / 2) * M_PI) / 180))),
        rt::Screen3D(
            {position.x - (width / 2),  position.y - (height / 2),  position.z},
            {0, height, 0}, {width, 0, 0})
        );
}
