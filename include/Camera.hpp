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
            Camera(const Point3D &ori, const Rectangle3D &scr) : origin(ori), screen(scr) {}

            Ray ray(double u, double v)
            {
                return Ray(this->origin, this->screen.pointAt(u, v) - this->origin);
            }

            Point3D origin;
            Rectangle3D screen;
    };
}
