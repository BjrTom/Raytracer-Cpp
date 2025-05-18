/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightFactory
*/

#include "LightFactory.cuh"

std::unique_ptr<rt::PointLight> LightFactory::createPointLight(const Values &map)
{
    if (!map.contains("position"))
        throw ParseError("Missing position");
    _pointB.setOrigin(map.at("position"));
    if (map.contains("color"))
        _pointB.setColor(map.at("color"));
    if (map.contains("brightness"))
        _pointB.setBrightness(map.at("brightness"));
    return std::make_unique<rt::PointLight>(_pointB.getLight());
}

std::unique_ptr<rt::DirectionalLight> LightFactory::createDirectionalLight(const Values &map)
{
    if (!map.contains("direction"))
        throw ParseError("Missing direction");
    _directionalB.setDirection(map.at("direction"));
    if (map.contains("color"))
        _directionalB.setColor(map.at("color"));
    if (map.contains("brightness"))
        _directionalB.setBrightness(map.at("brightness"));
    return std::make_unique<rt::DirectionalLight>(_directionalB.getLight());
}

std::unique_ptr<rt::AmbientLight> LightFactory::createAmbientLight(const Values &map)
{
    if (map.contains("color"))
        _ambientB.setColor(map.at("color"));
    if (map.contains("brightness"))
        _ambientB.setBrightness(map.at("brightness"));
    return std::make_unique<rt::AmbientLight>(_ambientB.getLight());
}
