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
#include "ObjReader.hpp"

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

template <class T, class Factory>
bool RayConfig::getObject(std::vector<T> &hittables, Factory factory,
    libconfig::Setting &object, const std::string &type)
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
    hittables.push_back(factory.createObject(type, settings));
    return true;
}

template <class T, class Factory>
bool RayConfig::getObjectList(std::vector<T> &hittables, Factory factory,
    const libconfig::Setting &parent, const std::string &type)
{
    if (!parent.exists(type) || !parent[type.c_str()].isList())
        return false;
    auto &objects = parent[type.c_str()];
    for (int i = 0; i < objects.getLength(); i++)
        try {
            getObject<T, Factory>(hittables, factory, objects[i], type);
        } catch (ParseError &e) {
            throw ParseError("at line " + std::to_string(objects[i].getSourceLine()) + ": " + e.what());
        }
    return true;
}

bool RayConfig::getModelList(HittableVector &hittable, libconfig::Setting &parent) {
    if (!parent.exists("models") || !parent["models"].isList())
        return false;
    auto &objects = parent["models"];
    for (int i = 0; i < objects.getLength(); i++) {
        auto &cur = objects[i];
        if (!cur.exists("file") || !cur["file"].isString())
            throw ParseError("Missing file for model");
        if (!(cur.exists("position") && cur["position"].isArray() &&
            cur["position"].getLength() == 3 && cur["position"][0].isNumber()))
            throw ParseError("Missing or invalid position for model");
        if (!(cur.exists("color") && cur["color"].isArray() &&
            cur["color"].getLength() == 3 && cur["color"][0].isNumber()))
            throw ParseError("Missing or invalid color for model");
        rt::Point origin(cur["position"][0], cur["position"][1], cur["position"][2]);
        double c1 = cur["color"][0];
        rt::Color color(c1 / 255.0,
            double(cur["color"][1]) / 255.0 , double(cur["color"][2]) / 255);
        objl::Loader loader;
        for (auto &o : loader.ReadFile(cur["file"], origin, color, 1))
            hittable.push_back(std::move(o));
    }
    return true;
}

HittableVector RayConfig::readPrimitives()
{
    HittableVector hittables;
    if (!_cfg.exists("primitives") || !_cfg.getRoot()["primitives"].isAggregate())
        throw ParseError("No primitives");
    auto &primitives = _cfg.getRoot()["primitives"];
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "spheres");
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "planes");
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "triangles");
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "rectangles");
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "cylinders");
    getObjectList<Shape, PrimitiveFactory>(hittables, _PFactory, primitives, "cones");
    getModelList(hittables, primitives);
    return hittables;
}

LightVector RayConfig::readLights()
{
    LightVector lightsources;
    if (!_cfg.exists("lights") || !_cfg.getRoot()["lights"].isAggregate())
        throw ParseError("No lights");
    auto &lights = _cfg.getRoot()["lights"];
    getObjectList<Light, LightFactory>(lightsources, _LFactory, lights, "point");
    getObjectList<Light, LightFactory>(lightsources, _LFactory, lights, "directional");
    return lightsources;
}

Light RayConfig::readAmbientLight()
{
    if (!_cfg.exists("lights") || !_cfg.getRoot()["lights"].isAggregate())
        throw ParseError("No lights");
    auto &lights = _cfg.getRoot()["lights"];
    if (!lights.exists("ambient") || !lights["ambient"].isAggregate())
        throw ParseError("Invalid Ambiant Light value");
    LightVector ambient;
    getObject<Light, LightFactory>(ambient, _LFactory, lights["ambient"], "ambient");
    return std::move(ambient.front());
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
    rt::Camera cam(
        rt::Point(position.x, position.y, position.z),
        rt::Screen(
            {position.x - (width / 2),  position.y + (height / 2),
                position.z + ((width / 2) / tan(((fov / 2) * M_PI) / 180))},
            {width, 0, 0}, {0, -height, 0})
    );
    if (lookupVector(camera, rotation, "rotation") && camera["rotation"].exists("angle")
        && camera["rotation"]["angle"].isNumber())
        cam.rotate(rotation, camera["rotation"]["angle"]);
    return cam;
}
