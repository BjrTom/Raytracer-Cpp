/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#include "PrimitiveFactory.hpp"
#include "Exceptions.hpp"

#include <iostream>

Shape PrimitiveFactory::createShape(const std::string &type, const Values &val)
{
    if (!_creators.contains(type))
        throw ParseError("Object type '" + type + "' does not exist");
    return (this->*(_creators.at(type)))(val);
}

std::unique_ptr<rt::Hittable> PrimitiveFactory::createSphere(const Values &map)
{
    if (!map.contains("position") || !map.contains("radius"))
        throw ParseError("Missing position or radius");
    _sphereB.setOrigin(map.at("position"));
    _sphereB.setRadius(map.at("radius").front());
    if (map.contains("color"))
        _sphereB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _sphereB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Sphere3D>(_sphereB.getSphere());
}

std::unique_ptr<rt::Hittable> PrimitiveFactory::createPlane(const Values &map)
{
    if (!map.contains("position") || !map.contains("normal"))
        throw ParseError("Missing position or normal");
    _planeB.setOrigin(map.at("position"));
    _planeB.setNormal(map.at("normal"));
    if (map.contains("color"))
        _planeB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _planeB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Plane>(_planeB.getPlane());
}

std::unique_ptr<rt::Hittable> PrimitiveFactory::createTriangle(const Values &map)
{
    if (!(map.contains("first") && map.contains("second") && map.contains("third")))
        throw ParseError("Missing either first, second or third point");
    _triangleB.setFirst(map.at("first"));
    _triangleB.setOrigin(map.at("first"));
    _triangleB.setSecond(map.at("second"));
    _triangleB.setThird(map.at("third"));
    if (map.contains("color"))
        _triangleB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _triangleB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Triangle3D>(_triangleB.getTriangle());
}
