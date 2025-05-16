/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#pragma once

#include "IAObject3D.hpp"
#include "LightSource.hpp"
#include "AmbientLight.hpp"
#include "Camera.hpp"
#include "Hittable.hpp"

#include <vector>
#include <memory>

namespace rt {
    class Scene {
        public:
            Scene(std::vector<std::unique_ptr<Hittable>> &objs, std::vector<std::unique_ptr<LightSource>> &lights, std::unique_ptr<LightSource> &ambient, Camera &cam)
            : objs(objs), lights(lights), ambient(ambient), cam(cam) {}

            std::vector<std::unique_ptr<Hittable>> &objs;
            std::vector<std::unique_ptr<LightSource>> &lights;
            std::unique_ptr<LightSource> &ambient;
            Camera &cam;
    };
}
