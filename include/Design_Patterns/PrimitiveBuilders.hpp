/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Builders
*/

#pragma once

#include "Sphere.hpp"
#include "Plane.hpp"
#include "Triangle.hpp"
#include "IBuilder.hpp"
#include "Exceptions.hpp"

#define CHECKSIZE(vec, s) if (vec.size() != int(s)) throw ParseError("Invalid Number of arguments");

class SphereBuilder : virtual public IBuilder {
    public:
        SphereBuilder() {
            reset();
        }

        void reset() override { _sphere = rt::Sphere(); }

        void setOrigin(const std::vector<double> &v) override
            { CHECKSIZE(v, 3)  _sphere.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECKSIZE(v, 3)  _sphere.color = rt::Color{v[0], v[1], v[2]}; }
        void setRadius(const double &r)
            { _sphere.radius = r; }
        void setRotation(const std::vector<double> &v)
            { CHECKSIZE(v, 3)  _sphere.rotate({v[0], v[1], v[2]}, v[4]); }
        rt::Sphere getSphere()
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

        void setOrigin(const std::vector<double> &v) override
            { CHECKSIZE(v, 3) _plane.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECKSIZE(v, 3) _plane.color = rt::Color{v[0], v[1], v[2]}; }
        void setNormal(const std::vector<double> &v)
            { CHECKSIZE(v, 3) _plane.normal = rt::Point{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { CHECKSIZE(v, 4) _plane.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Plane getPlane()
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

        void setOrigin(const std::vector<double> &v) override
            { CHECKSIZE(v, 3) _triangle.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { CHECKSIZE(v, 3) _triangle.color = rt::Color{v[0], v[1], v[2]}; }
        void setFirst(const std::vector<double> &v)
            { CHECKSIZE(v, 3) _triangle.a = rt::Point{v[0], v[1], v[2]}; }
        void setSecond(const std::vector<double> &v)
            { CHECKSIZE(v, 3) _triangle.b = rt::Point{v[0], v[1], v[2]}; }
        void setThird(const std::vector<double> &v)
            { CHECKSIZE(v, 3) _triangle.c = rt::Point{v[0], v[1], v[2]}; }
        void setRotation(const std::vector<double> &v)
            { CHECKSIZE(v, 4) _triangle.rotate({v[0], v[1], v[2]}, v[3]); }
        rt::Triangle getTriangle()
            { auto p = _triangle; reset(); return p; }

    private:
        rt::Triangle _triangle;
};
