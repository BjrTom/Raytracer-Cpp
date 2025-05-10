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

		// The case where the ray is parallel to the plane
		if (a == 0)
			return false;
		// The case where the ray and the plane will intersect
        double b = Vector(this->origin - ray.getOrigin()).dot(this->normal) / ray.direction.dot(normal);
        // double b = normal.dot(ray.origin + (normal * (Vector(origin).length() * -1)));
        hPoint = (Point)(ray.getOrigin() + (ray.direction * b));
        // return -1 * b / a;
        return b >= 0;
	}
}
