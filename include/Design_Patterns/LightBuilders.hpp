/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightBuilders
*/

#pragma once

#include "IBuilder.hpp"

#include "Light.hpp"

class PointLightBuilder : public IBuilder {
    public:
        PointLightBuilder(): _light(rt::Point(), rt::Color(), 1) {
            reset();
        }

        void reset() override { _light = {rt::Point(), rt::Color(), 1}; }

        // if (v.size() < 3) throw RayConfig::ParseError("sphere origin value is missing parameters");
        void setOrigin(const std::vector<double> &v) override
            { _light.origin = rt::Point{v[0], v[1], v[2]}; }
        void setColor(const std::vector<double> &v) override
            { _light.color = rt::Color{v[0], v[1], v[2]}; }
        void setBrightness(double &b)
            { _light.brightness = b; }

    private:
        rt::LightSource _light;
};
