/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#pragma once

#include <string>
#include <libconfig.h++>
#include <exception>
#include <vector>

#include "Rectangle3D.hpp"
#include "Camera.hpp"
#include "Light.hpp"

#include "Sphere3D.hpp"
#include "Plane.hpp"

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        void readSpheres(std::vector<std::unique_ptr<rt::Hittable>> &objs) const;
        void readPlans(std::vector<std::unique_ptr<rt::Hittable>> &objs) const;
        void readLights(std::vector<std::unique_ptr<rt::LightSource>> &lights) const;
        rt::Camera readCamera() const;

        class FileError final : public std::exception {
            public:
                FileError(const std::string &msg): _str("File: " + msg) {}
                const char *what() const throw() override { return _str.c_str(); }
            private:
                std::string _str;
        };
        class ParseError final : public std::exception {
            public:
                ParseError(const std::string &msg): _str("Parse: " + msg) {}
                const char *what() const throw() override { return _str.c_str(); }
            private:
                std::string _str;
        };

    private:
        libconfig::Config _cfg;
        std::string _filename;
};
