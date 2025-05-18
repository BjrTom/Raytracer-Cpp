/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#include <sstream>
#include <memory>

#include "RayConfig.cuh"
#include "Exceptions.cuh"
#include "ObjReader.cuh"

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

bool RayConfig::getModelList(std::vector<std::unique_ptr<rt::Triangle>> &triangles,
    std::vector<std::unique_ptr<rt::Rectangle>> &rectangles)
{
    if (!_cfg.exists("primitives") || !_cfg.getRoot()["primitives"].isAggregate())
        throw ParseError("No primitives");
    auto &parent = _cfg.getRoot()["primitives"];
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
        rt::Color color(c1 / 255.0, double(cur["color"][1]) / 255.0 , double(cur["color"][2]) / 255);

        objl::Loader loader;
        loader.ReadFile(cur["file"], origin, color, triangles, rectangles);
    }
    return true;
}

std::unique_ptr<rt::AmbientLight> RayConfig::readAmbientLight()
{
    if (!_cfg.exists("lights") || !_cfg.getRoot()["lights"].isAggregate())
        throw ParseError("No lights");
    auto &lights = _cfg.getRoot()["lights"];
    if (!lights.exists("ambient") || !lights["ambient"].isAggregate())
        throw ParseError("Invalid Ambiant Light value");
    std::vector<std::unique_ptr<rt::AmbientLight>> ambient;
    getObject<rt::AmbientLight, LightFactory>(ambient, _LFactory, lights["ambient"], &LightFactory::createAmbientLight);
    return std::move(ambient.front());
}

bool lookupVector(const libconfig::Setting &root, rt::AObject &point, const char *value = nullptr)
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
rt::Camera RayConfig::readCamera()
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
