/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Builders
*/

#pragma once

#include "Sphere3D.hpp"
#include "Plane.hpp"
#include "IBuilder.hpp"

class SphereBuilder : virtual public IBuilder {
    public:
        SphereBuilder() {
            reset();
        }

        void reset() override { _sphere = rt::Sphere3D(); }

        void setOrigin(const std::vector<double> &v) override
            { _sphere.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { _sphere.color = rt::Color{v[0], v[1], v[2]}; }
        void setRadius(const double &r)
            { _sphere.radius = r; }
        void setRotation(const std::vector<double> &v)
            { _sphere.rotate({v[0], v[1], v[2]}); }
        rt::Sphere3D getSphere()
            { auto s = _sphere; reset(); return s; }

    private:
        rt::Sphere3D _sphere;
};

class PlaneBuilder : virtual public IBuilder {
    public:
        PlaneBuilder() {
            reset();
        }

        void reset() override { _plane = rt::Plane(); }

        void setOrigin(const std::vector<double> &v) override
            { _plane.origin = rt::Point{v[0], v[1], v[2]}; }
        void setNormal(const std::vector<double> &v)
            { _plane.normal = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v)
            { _plane.color = rt::Color{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { _plane.rotate({v[0], v[1], v[2]}); }
        rt::Plane getPlane()
            { auto p = _plane; reset(); return p; }

    private:
        rt::Plane _plane;
};
