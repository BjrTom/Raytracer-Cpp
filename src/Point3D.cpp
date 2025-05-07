/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#include "Point3D.hpp"

namespace rt
{
    Point3D Point3D::operator+(Vector3D const &vect) const
    { return {this->x + vect.x, this->y + vect.y, this->z + vect.z}; }

    Point3D Point3D::operator-(Vector3D const &vect) const
    { return {this->x - vect.x, this->y - vect.y, this->z - vect.z}; }

    Point3D Point3D::operator*(Vector3D const &vect) const
    { return {this->x * vect.x, this->y * vect.y, this->z * vect.z}; }


    bool Point3D::isZero()
    {
        if (this->x == 0 && this->y == 0 && this->z == 0)
            return true;
        return false;
    }
} // namespace rt
