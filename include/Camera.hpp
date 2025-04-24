/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#include "Rectangle3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {
    class Camera {
        public:
            Camera(const Math::Point3D &ori, const Rectangle3D &scr) : origin(ori), screen(scr) {}

            RayTracer::Ray ray(double u, double v)
            {
                return RayTracer::Ray(this->origin, this->screen.pointAt(u, v) - this->origin);
            }

            Math::Point3D origin;
            Rectangle3D screen;
    };
}
