/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightFactory
*/

#pragma once

#include <map>
#include "LightBuilders.cuh"

using Values = std::map<std::string, std::vector<double>>;

class LightFactory {
    public:
        std::unique_ptr<rt::PointLight> createPointLight(const Values &);
        std::unique_ptr<rt::DirectionalLight> createDirectionalLight(const Values &);
        std::unique_ptr<rt::AmbientLight> createAmbientLight(const Values &);
    private:
        PointLightBuilder _pointB;
        DirectionalLightBuilder _directionalB;
        AmbientLightBuilder _ambientB;
};
