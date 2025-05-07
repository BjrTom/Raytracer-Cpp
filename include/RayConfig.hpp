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

#include "Sphere.hpp"

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        std::vector<rt::Sphere> readSpheres(void);

        class FileError: std::exception {
            public:
                FileError(const std::string &msg): _str("Error: " + msg) {}
                const char *what() { return _str.c_str(); }
            private:
                std::string _str;
        };

    private:
        libconfig::Config _cfg;
        std::string _filename;
};
