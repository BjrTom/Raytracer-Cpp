/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#include <exception>
#include <iostream>
#include <sstream>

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
bool lookupColor(const libconfig::Setting &root, rt::Color &dest)
{
    try {
        root["color"].lookupValue("r", dest.r);
        root["color"].lookupValue("g", dest.g);
        root["color"].lookupValue("b", dest.b);
        return true;
    } catch (libconfig::SettingNotFoundException &e) {
        return false;
    }
}

bool lookupVector(const libconfig::Setting &root, rt::AObject &point, const std::string &value="")
{
    if (value == "")
        return root.lookupValue("x", point.x)
            && root.lookupValue("y", point.y)
            && root.lookupValue("z", point.z);
    try {
        root[value].lookupValue("x", point.x);
        root[value].lookupValue("y", point.y);
        root[value].lookupValue("z", point.z);
        return true;
    } catch (libconfig::SettingNotFoundException &e) {
        return false;
    }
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
        if (!lookupColor(sphere, color))
            throw ParseError("Missing or invalid color values for sphere nb." + std::to_string(i));
        sphereVector.push_back(rt::Sphere3D(pos, r, color));
    }
    return sphereVector;
}

std::vector<rt::LightSource> RayConfig::readLights(void)
{
    std::vector<rt::LightSource> lightVector;
    const libconfig::Setting &lights = _cfg.getRoot()["lights"]["point"];

    for(int i = 0; i < lights.getLength(); ++i) {
        const libconfig::Setting &light = lights[i];
        rt::Point pos;
        rt::Color color;
        float brightness;

        if (!(lookupVector(light, pos)))
            throw ParseError("Missing position values for point light nb." + std::to_string(i));
        if (!lookupColor(light, color))
            color = {255, 255, 255};
        if (!light.lookupValue("brightness", brightness)
            || brightness > 1 || brightness < 0)
            brightness = 1;
        lightVector.push_back(rt::LightSource(pos, color, brightness));
    }
    return lightVector;
}

/* Calcul FOV: F=A/tan(a) ou F = distance de l'origine, A = écran.X / 2 et a = fov / 2*/
rt::Camera RayConfig::readCamera(void)
{
    const libconfig::Setting &camera = _cfg.getRoot()["camera"];
    double width, height;
    rt::Point position;
    rt::Point rotation;
    double fov;

    if (!(lookupVector(camera, position, "position")))
        throw ParseError("Missing position values for camera.");
    if (!(camera["resolution"].lookupValue("width", width)
        && camera["resolution"].lookupValue("height", height)))
        throw ParseError("Missing resolution for camera.");
    if (!(camera.lookupValue("fieldOfView", fov)))
        throw ParseError("Missing FOV for camera.");
    if (!(lookupVector(camera["resolution"], rotation))) {}

    return rt::Camera(
        rt::Point(position.x, position.y, position.z - ((width / 2) / tan(((fov / 2) * M_PI) / 180))),
        rt::Screen3D(
            {position.x - (width / 2),  position.y - (height / 2),  position.z},
            {0, height, 0}, {width, 0, 0})
        );
}
