/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Builders
*/

#pragma once

#include "IBuilder.hpp"

#include "Sphere.hpp"
#include "Plane.hpp"
#include "Triangle.hpp"
#include "Cylinder.hpp"
#include "Cone.hpp"
#include "Rectangle.hpp"

class SphereBuilder : virtual public IBuilder {
    public:
        SphereBuilder() {
            reset();
        }

        void reset() override { _sphere = rt::Sphere(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3)  _sphere.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3)  _sphere.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setRadius(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _sphere.radius = v.front(); }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 3)  _sphere.rotate({v[0], v[1], v[2]}, v[4]); }
        rt::Sphere getShape()
            { auto s = _sphere; reset(); return s; }

    private:
        rt::Sphere _sphere;
};

class PlaneBuilder : virtual public IBuilder {
    public:
        PlaneBuilder() {
            reset();
        }

        void reset() override { _plane = rt::Plane(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _plane.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _plane.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setNormal(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _plane.normal = rt::Point{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 4) _plane.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Plane getShape()
            { auto p = _plane; reset(); return p; }

    private:
        rt::Plane _plane;
};

class TriangleBuilder : virtual public IBuilder {
    public:
        TriangleBuilder() {
            reset();
        }

        void reset() override { _triangle = rt::Triangle(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _triangle.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _triangle.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setFirst(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _triangle.a = rt::Point{v[0], v[1], v[2]}; }
        void setSecond(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _triangle.b = rt::Point{v[0], v[1], v[2]}; }
        void setThird(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _triangle.c = rt::Point{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 4) _triangle.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Triangle getShape()
            { auto p = _triangle; reset(); return p; }

    private:
        rt::Triangle _triangle;
};

class RectangleBuilder : virtual public IBuilder {
    public:
        RectangleBuilder() {
            reset();
        }

        void reset() override { _rectangle = rt::Rectangle(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _rectangle.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _rectangle.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setWidth(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _rectangle.width = rt::Vector{v[0], v[1], v[2]}; }
        void setHeight(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _rectangle.height = rt::Vector{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 4) _rectangle.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Rectangle getShape()
            { auto p = _rectangle; reset(); return p; }

    private:
        rt::Rectangle _rectangle;
};

class CylinderBuilder : virtual public IBuilder {
    public:
        CylinderBuilder() {
            reset();
        }

        void reset() override { _cylinder = rt::Cylinder(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _cylinder.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _cylinder.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setRadius(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _cylinder.radius = v.front(); }
        void setHeight(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _cylinder.height = v.front(); }
        void setAxis(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _cylinder.axis = rt::Vector(v[0], v[1], v[2]).normalize(); }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 4) _cylinder.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Cylinder getShape()
            { auto p = _cylinder; reset(); return p; }

    private:
        rt::Cylinder _cylinder;
};

class ConeBuilder : virtual public IBuilder {
    public:
        ConeBuilder() {
            reset();
        }

        void reset() override { _cone = rt::Cone(); }

        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _cone.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _cone.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setRadius(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _cone.radius = v.front(); }
        void setHeight(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _cone.height = v.front(); }
        void setAxis(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _cone.axis = rt::Vector(v[0], v[1], v[2]).normalize(); }
        void setRotation(const std::vector<double> &v)
            { CHECK_SIZE(v, 4) _cone.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Cone getShape()
            { auto p = _cone; reset(); return p; }

    private:
        rt::Cone _cone;
};
