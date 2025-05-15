/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#include <exception>
#include <iostream>
#include <sstream>
#include <memory>

#include "RayConfig.hpp"
#include "Hittable.hpp"
#include "Scene.hpp"
#include "Exceptions.hpp"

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

bool RayConfig::getHittable(HittableVector &hittables, libconfig::Setting &object,
    const std::string &type)
{
    std::map<std::string, std::vector<double>> settings;

    for (int i = 0; i < object.getLength(); i++) {
        auto &var = object[i];
        std::string name = var.getName();
        std::vector<double> values;

        if (var.isArray()) {
            for (int j = 0; j < var.getLength(); j++)
                values.push_back(var[j]);
            settings.emplace(name, values);
        }
        if (var.isNumber()) {
            values.push_back(double(var));
            settings.emplace(name, values);
        }
    }
    if (object.getLength() == 0)
        return false;
    hittables.push_back(_PFactory.createShape(type, settings));
    return true;
}

bool RayConfig::getHittableList(HittableVector &hittables,
    const libconfig::Setting &parent, const std::string &type)
{
    if (!parent.exists(type) || !parent[type.c_str()].isList())
        return false;
    auto &objects = parent[type.c_str()];
    for (int i = 0; i < objects.getLength(); i++)
        try {
            getHittable(hittables, objects[i], type);
        } catch (ParseError &e) {
            throw ParseError("at line " + std::to_string(objects[i].getSourceLine()) + ": " + e.what());
        }
    return true;
}

HittableVector RayConfig::readPrimitives()
{
    HittableVector hittables;
    if (!_cfg.exists("primitives") || !_cfg.getRoot()["primitives"].isAggregate())
        throw ParseError("No primitives");
    auto &primitives = _cfg.getRoot()["primitives"];
    getHittableList(hittables, primitives, "spheres");
    getHittableList(hittables, primitives, "planes");
    getHittableList(hittables, primitives, "triangles");
    return hittables;
}


bool RayConfig::getLightSource(LightVector &lights, libconfig::Setting &object, const std::string &type)
{
    std::map<std::string, std::vector<double>> settings;

    for (int i = 0; i < object.getLength(); i++) {
        auto &var = object[i];
        std::string name = var.getName();
        std::vector<double> values;

        if (var.isArray()) {
            for (int j = 0; j < var.getLength(); j++)
                values.push_back(var[j]);
            settings.emplace(name, values);
        }
        if (var.isNumber()) {
            values.push_back(double(var));
            settings.emplace(name, values);
        }
    }
    if (object.getLength() == 0)
        return false;
    lights.push_back(_LFactory.createLight(type, settings));
    return true;
}

bool RayConfig::getLightSourceList(LightVector &lights, const libconfig::Setting &parent, const std::string &type)
{
    if (!parent.exists(type) || !parent[type.c_str()].isList())
        return false;
    auto &objects = parent[type.c_str()];
    for (int i = 0; i < objects.getLength(); i++)
        try {
            // lights.push_back(std::make_unique<rt::DirectionalLight>(rt::DirectionalLight({0, 0, 0})));
            getLightSource(lights, objects[i], type);
        } catch (ParseError &e) {
            throw ParseError("at line " + std::to_string(objects[i].getSourceLine()) + ": " + e.what());
        }
    return true;
}

LightVector RayConfig::readLights()
{
    LightVector lightsources;
    if (!_cfg.exists("lights") || !_cfg.getRoot()["lights"].isAggregate())
        throw ParseError("No lights");
    auto &lights = _cfg.getRoot()["lights"];
    getLightSourceList(lightsources, lights, "point");
    getLightSourceList(lightsources, lights, "directional");
    return lightsources;
}

bool lookupVector(const libconfig::Setting &root, rt::AObject &point, const char *value=NULL)
{
    if (value == NULL)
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
        rt::Point(position.x, position.y, position.z),
        rt::Screen(
            {position.x - (width / 2),  position.y + (height / 2),  position.z + ((width / 2) / tan(((fov / 2) * M_PI) / 180))},
            {width, 0, 0}, {0, -height, 0})
        );
}
