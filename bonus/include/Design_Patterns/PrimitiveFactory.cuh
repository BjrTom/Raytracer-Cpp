/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PrimitiveFactory
*/

#pragma once

#include <map>
#include "PrimitiveBuilders.cuh"

using Values = std::map<std::string, std::vector<double>>;

class PrimitiveFactory {
    public:
        std::unique_ptr<rt::Sphere> createSphere(const Values &);
        std::unique_ptr<rt::Plane> createPlane(const Values &);
        std::unique_ptr<rt::Triangle> createTriangle(const Values &);
        std::unique_ptr<rt::Rectangle> createRectangle(const Values &);
        std::unique_ptr<rt::Cylinder> createCylinder(const Values &);
        std::unique_ptr<rt::Cone> createCone(const Values &);

    private:
        SphereBuilder _sphereB;
        PlaneBuilder _planeB;
        TriangleBuilder _triangleB;
        RectangleBuilder _rectangleB;
        CylinderBuilder _cylinderB;
        ConeBuilder _coneB;
};
