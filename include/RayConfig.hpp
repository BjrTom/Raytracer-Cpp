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
#include "Camera.hpp"

using HittableVector = std::vector<std::unique_ptr<rt::Hittable>>;
using LightVector = std::vector<std::unique_ptr<rt::LightSource>>;

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        HittableVector readPrimitives();
        LightVector readLights();

        template <class T, class Factory>
        bool getObject(std::vector<T> &hittables, Factory factory,
            libconfig::Setting &object, const std::string &type);

        template <class T, class Factory>
        bool getObjectList(std::vector<T> &hittables, Factory factory,
            const libconfig::Setting &parent, const std::string &type);

        rt::Camera readCamera();
        Light readAmbientLight();
        bool getModelList(HittableVector &hittable, libconfig::Setting &parent);

    private:
        libconfig::Config _cfg;
        std::string _filename;
        PrimitiveFactory _PFactory;
        LightFactory _LFactory;
};
