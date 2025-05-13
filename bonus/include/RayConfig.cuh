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

#include "Rectangle3D.cuh"
#include "Camera.cuh"
#include "Light.cuh"

#include "Sphere3D.cuh"
#include "Plane.cuh"

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        void readSpheres(std::vector<std::unique_ptr<rt::Sphere3D>> &objs);
        void readPlans(std::vector<std::unique_ptr<rt::Hittable>> &objs);
        void readLights(std::vector<std::unique_ptr<rt::LightSource>> &lights);
        rt::Camera readCamera(void);

        class FileError: public std::exception {
            public:
                FileError(const std::string &msg): _str("File: " + msg) {}
                const char *what() const throw() override { return _str.c_str(); }
            private:
                std::string _str;
        };
        class ParseError: public std::exception {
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
