/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightFactory
*/

#pragma once

#include <map>
#include <memory>

#include "LightBuilders.hpp"

using Values = std::map<std::string, std::vector<double>>;
using Light = std::unique_ptr<rt::LightSource>;

class LightFactory {
    public:
        LightFactory() : _creators({
            {"point", &LightFactory::createPointLight},
            {"points", &LightFactory::createPointLight},
            {"directional", &LightFactory::createDirectionalLight},
            {"directionals", &LightFactory::createDirectionalLight},
            {"ambient", &LightFactory::createAmbientLight},
        }) {}

        Light createObject(const std::string &type, const Values &);

    private:
        std::map<std::string, Light (LightFactory::*)(const Values &)> _creators;
        Light createPointLight(const Values &);
        PointLightBuilder _pointB;
        Light createDirectionalLight(const Values &);
        DirectionalLightBuilder _directionalB;
        Light createAmbientLight(const Values &);
        AmbientLightBuilder _ambientB;
};
