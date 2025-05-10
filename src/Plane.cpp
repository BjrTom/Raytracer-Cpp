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
        Vector origin = ray.origin;
        double dist = ray.direction.length();

		double a = ray.direction.dot(axis);

		// The case where the ray is parallel to the plane
		if (a == 0)
			return false;
		// The case where the ray and the plane will intersect
        double b = axis.dot(ray.origin + (axis * (Vector(origin).length() * -1)));
        -1 * b / a;
        // hPoint = (Point)(ray.origin + (ray.direction * k));
	}

    /* normal/axis ->
    Vect X (1,0,0);
    Vect Y (0,1,0);
    Vect Z (0,0,1);
    */

    // bool Plane::hits(const Ray3D &ray, Point &hPoint, int racine) const
    // {
    //     Vector N = this->origin - ray.origin;

    //     double a = ray.direction.dot(ray.direction);
    //     double b = ray.direction.dot(N) * -2;
    //     double c = N.dot(N) - (this->radius * this->radius);

    //     double delta = this->discriminant(a, b, c);
    
    //     if (delta >= 0) {
    //         double k = racine == 1 ? this->racinesPos(a, b, c) : this->racinesNeg(a, b, c);
    //         hPoint = (Point)(ray.origin + (ray.direction * k));
    //         return true;
    //     }
    //     return false;
    // }
}
