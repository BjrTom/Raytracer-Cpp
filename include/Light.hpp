/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Light
*/

#pragma once

#include "Ray.hpp"

#define OP(sign, ret, type) ret operator sign(type const &var) const;
#define OPEQ(sign, ret, type) ret &operator sign(type const &var);

namespace rt
{

    class LightSource {
        public:
            LightSource(Point3D origin, float brightness)
                : origin(origin), brightness(brightness) {}

            Point3D origin;
            float brightness;
    };

} // namespace rt
