/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Shpere
*/

#include <cmath>
#include <iostream>

#include "Plane.hpp"

namespace rt
{
    bool Plane::hits(const Ray3D &ray, Point &hPoint, int) const
    {
        Vector origin = ray.getOrigin();

		double a = ray.direction.dot(this->normal);

		if (a == 0)
			return false;
        double b = Vector(this->origin - ray.getOrigin()).dot(this->normal) / ray.direction.dot(normal);
        hPoint = (Point)(ray.getOrigin() + (ray.direction * b));
        return b >= 0;
	}
}
