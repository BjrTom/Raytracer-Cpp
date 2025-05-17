/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightSource
*/

#include "LightSource.hpp"
#include "Scene.hpp"

bool rt::LightSource::isBlocked(const Scene &scene, const Ray &shadowRay,
const std::unique_ptr<rt::Hittable> &obj) const
{
    for (auto &otherObj: scene.objs) {
        if (otherObj->color == obj->color
            && otherObj->origin == obj->origin) {
            continue;
        }
        Point blockPoint;
        if (otherObj->hits(shadowRay, blockPoint, 2)
            && this->getVector(blockPoint).length() < shadowRay.direction.length()
            && IS_CLOSE(shadowRay.direction.normalize(), this->getVector(blockPoint).normalize())) {
            return true;
        }
    }
    return false;
}
