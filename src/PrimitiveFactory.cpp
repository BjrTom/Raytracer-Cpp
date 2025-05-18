/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#include "PrimitiveFactory.hpp"
#include "Exceptions.hpp"

#include <iostream>

Shape PrimitiveFactory::createObject(const std::string &type, const Values &val)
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
    _sphereB.setRadius(map.at("radius"));
    if (map.contains("color"))
        _sphereB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _sphereB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Sphere>(_sphereB.getShape());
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
    return std::make_unique<rt::Plane>(_planeB.getShape());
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
    return std::make_unique<rt::Triangle>(_triangleB.getShape());
}

std::unique_ptr<rt::Hittable> PrimitiveFactory::createRectangle(const Values &map)
{
    if ( !(map.contains("position")) && !(map.contains("width") && map.contains("height")))
        throw ParseError("Missing either first, second or third point");
    _rectangleB.setOrigin(map.at("position"));
    _rectangleB.setHeight(map.at("height"));
    _rectangleB.setWidth(map.at("width"));
    if (map.contains("color"))
        _rectangleB.setColor(map.at("color"));
    return std::make_unique<rt::Rectangle>(_rectangleB.getShape());
}

Shape PrimitiveFactory::createCylinder(const Values &map)
{
    if (!(map.contains("position") && map.contains("radius")
        && map.contains("height") && map.contains("axis")))
        throw ParseError("Missing position, radius, height or axis");
    _cylinderB.setOrigin(map.at("position"));
    _cylinderB.setRadius(map.at("radius"));
    _cylinderB.setHeight(map.at("height"));
    _cylinderB.setAxis(map.at("axis"));
    if (map.contains("color"))
        _cylinderB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _cylinderB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Cylinder>(_cylinderB.getShape());
}

Shape PrimitiveFactory::createCone(const Values &map)
{
    if (!(map.contains("position") && map.contains("radius")
        && map.contains("height") && map.contains("axis")))
        throw ParseError("Missing position, radius, height or axis");
    _coneB.setOrigin(map.at("position"));
    _coneB.setRadius(map.at("radius"));
    _coneB.setHeight(map.at("height"));
    _coneB.setAxis(map.at("axis"));
    if (map.contains("color"))
        _coneB.setColor(map.at("color"));
    if (map.contains("rotation"))
        _coneB.setRotation(map.at("rotation"));
    return std::make_unique<rt::Cone>(_coneB.getShape());
}
