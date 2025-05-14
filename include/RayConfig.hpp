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

#include "PrimitiveFactory.hpp"
#include "LightFactory.hpp"

using HittableVector = std::vector<std::unique_ptr<rt::Hittable>>;

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        HittableVector readPrimitives();
        bool getHittableList(HittableVector &hittables,
            const libconfig::Setting &parent, const std::string &type);
        bool getHittable(HittableVector &hittables,
            libconfig::Setting &object, const std::string &type);

    private:
        libconfig::Config _cfg;
        std::string _filename;
        PrimitiveFactory _PFactory;
};
