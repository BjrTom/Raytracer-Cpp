/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightBuilders
*/

#pragma once

#include "IBuilder.hpp"

#include "PointLight.hpp"
#include "DirectionalLight.hpp"
#include "AmbientLight.hpp"

class PointLightBuilder : public IBuilder {
    public:
        PointLightBuilder(): _light(rt::Point()) {
            reset();
        }

        void reset() override { _light = rt::PointLight{rt::Point()}; }

        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _light.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setOrigin(const std::vector<double> &v)
            { CHECK_SIZE(v, 3) _light.origin = rt::Point{v[0], v[1], v[2]}; }
        void setBrightness(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _light.brightness = v.front(); }
        rt::PointLight getLight()
            { auto s = _light; reset(); return s; }

    private:
        rt::PointLight _light;
};

class DirectionalLightBuilder : public IBuilder {
    public:
        DirectionalLightBuilder(): _light(rt::Point()) {
            reset();
        }

        void reset() override { _light = rt::DirectionalLight{rt::Point()}; }

        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _light.color = rt::Color{v[0] / 255.0, v[1] / 255.0, v[2] / 255.0}; }
        void setDirection(const std::vector<double> &v)
            { CHECK_SIZE(v, 3)  _light.direction = rt::Vector{v[0], v[1], v[2]}; }
        void setBrightness(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _light.brightness = v.front(); }
        rt::DirectionalLight getLight()
            { auto s = _light; reset(); return s; }

    private:
        rt::DirectionalLight _light;
};

class AmbiantLightBuilder : public IBuilder {
    public:
        AmbiantLightBuilder(): _light() {
            reset();
        }

        void reset() override { _light = rt::AmbientLight{}; }

        void setColor(const std::vector<double> &v) override
            { CHECK_SIZE(v, 3) _light.color = rt::Color{v[0], v[1], v[2]}; }
        void setBrightness(const std::vector<double> &v)
            { CHECK_SIZE(v, 1) _light.brightness = v.front(); }
        rt::AmbientLight getLight()
            { auto s = _light; reset(); return s; }


    private:
        rt::AmbientLight _light;
};
