/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#include "Point3D.hpp"

namespace Math
{
    Point3D Point3D::operator+(Vector3D const &vect) const
    { return Point3D(this->x + vect.x, this->y + vect.y, this->z + vect.z); }

    Point3D &Point3D::operator+=(Vector3D const &vect)
    { this->x += vect.x; this->y += vect.y; this->z += vect.z; return *this; }

    Vector3D Point3D::operator-(Point3D const &point) const
    { return Vector3D(this->x - point.x, this->y - point.y, this->z - point.z); }
} // namespace Math

