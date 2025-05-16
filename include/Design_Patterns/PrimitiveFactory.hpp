/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#pragma once

#include <map>
#include <memory>

#include "PrimitiveBuilders.hpp"

using Values = std::map<std::string, std::vector<double>>;
using Shape = std::unique_ptr<rt::Hittable>;

class PrimitiveFactory {
    public:
        PrimitiveFactory() : _creators({
            {"sphere", &PrimitiveFactory::createSphere},
            {"spheres", &PrimitiveFactory::createSphere},
            {"planes", &PrimitiveFactory::createPlane},
            {"plane", &PrimitiveFactory::createPlane},
            {"triangles", &PrimitiveFactory::createTriangle},
            {"triangle", &PrimitiveFactory::createTriangle},
            {"rectangles", &PrimitiveFactory::createRectangle},
            {"rectangle", &PrimitiveFactory::createRectangle},
            {"cylinders", &PrimitiveFactory::createCylinder},
            {"cylinder", &PrimitiveFactory::createCylinder},
            {"cones", &PrimitiveFactory::createCone},
            {"cone", &PrimitiveFactory::createCone},
            // {"rectangle", &PrimitiveFactory::createRectangle},
        }) {}

        Shape createObject(const std::string &type, const Values &);

    private:
        std::map<std::string, Shape (PrimitiveFactory::*)(const Values &)> _creators;
        Shape createSphere(const Values &);
        SphereBuilder _sphereB;
        Shape createPlane(const Values &);
        PlaneBuilder _planeB;
        Shape createTriangle(const Values &);
        TriangleBuilder _triangleB;
        Shape createRectangle(const Values &);
        RectangleBuilder _rectangleB;
        Shape createCylinder(const Values &);
        CylinderBuilder _cylinderB;
        Shape createCone(const Values &);
        ConeBuilder _coneB;
};
