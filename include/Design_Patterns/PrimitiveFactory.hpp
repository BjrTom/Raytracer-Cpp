/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#pragma once

#include <map>
#include <functional>
#include <memory>

#include "Hittable.hpp"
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
            // {"rectangle", &PrimitiveFactory::createRectangle},
            // {"triangle", &PrimitiveFactory::createTriangle},
        }) {}

        Shape createShape(const std::string &type, const Values &);

    private:
        std::map<std::string, Shape (PrimitiveFactory::*)(const Values &)> _creators;
        std::unique_ptr<rt::Hittable> createSphere(const Values &);
        SphereBuilder _sphereB;
        std::unique_ptr<rt::Hittable> createPlane(const Values &);
        PlaneBuilder _planeB;
        // std::unique_ptr<rt::Hittable> createRectangle(Values);
        // std::unique_ptr<rt::Hittable> createTriangle(Values);
};
