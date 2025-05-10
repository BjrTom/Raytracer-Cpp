/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Scene
*/

#include "IAObject3D.hpp"
#include "Light.hpp"
#include "Camera.hpp"

#include <vector>
#include <memory>

namespace rt {
    
    class Scene {
        public:
            Scene(std::vector<std::unique_ptr<IObject3D>> &objs, std::vector<std::unique_ptr<LightSource>> &lights, Camera &cam)
            : objs(objs), lights(lights), cam(cam) {}

            std::vector<std::unique_ptr<IObject3D>> &objs;
            std::vector<std::unique_ptr<LightSource>> &lights;
            Camera &cam;

    };
}