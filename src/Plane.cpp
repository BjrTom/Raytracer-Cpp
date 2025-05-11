/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#include "Plane.hpp"
#include "Ray3D.hpp"

namespace rt
{
    bool Plane::hits(const Ray3D &ray, Point &hPoint, int) const
    {
        Vector origin = ray.getOrigin();

		if (ray.direction.dot(this->normal) == 0)
			return false;
        const double b = Vector(this->origin - ray.getOrigin()).dot(this->normal) / ray.direction.dot(normal);
        hPoint = (Point)(ray.getOrigin() + (ray.direction * b));
        return b >= 0;
	}
}
