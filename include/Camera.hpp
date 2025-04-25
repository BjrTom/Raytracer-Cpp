/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Camera
*/

#include "Rectangle3D.hpp"
#include "Point3D.hpp"

namespace rt {
    class Camera {
        public:
            Camera(const rt::Point3D &ori, const Rectangle3D &scr) : origin(ori), screen(scr) {}

            rt::Ray ray(double u, double v)
            {
                return rt::Ray(this->origin, this->screen.pointAt(u, v) - this->origin);
            }

            rt::Point3D origin;
            Rectangle3D screen;
    };
}
