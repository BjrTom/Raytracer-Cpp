/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#include <cmath>

#include "Vector3D.hpp"

namespace rt
{
    double Vector3D::length() const
    {
        return std::sqrt(std::pow(x, 2) + std::pow(y, 2) + std::pow(z, 2));
    }

    double Vector3D::dot(Vector3D const &vect) const
    {
        return ((this->x * vect.x) + (this->y * vect.y) + (this->z * vect.z));
    }

    Vector3D Vector3D::normalize()
    {
        double len = this->length();

        return *this / len;
    }

    Vector3D Vector3D::operator+(Vector3D const &vect) const
    { return Vector3D(this->x + vect.x, this->y + vect.y, this->z + vect.z); }
    Vector3D &Vector3D::operator+=(Vector3D const &vect)
    { this->x += vect.x; this->y += vect.y; this->z += vect.z; return *this; }

    Vector3D Vector3D::operator-(Vector3D const &vect) const
    { return Vector3D(this->x - vect.x, this->y - vect.y, this->z - vect.z); }
    Vector3D &Vector3D::operator-=(Vector3D const &vect)
    { this->x -= vect.x; this->y -= vect.y; this->z -= vect.z; return *this; }

    Vector3D Vector3D::operator*(Vector3D const &vect) const
    { return Vector3D(this->x * vect.x, this->y * vect.y, this->z * vect.z); }
    Vector3D &Vector3D::operator*=(Vector3D const &vect)
    { this->x *= vect.x; this->y *= vect.y; this->z *= vect.z; return *this; }
    Vector3D Vector3D::operator*(double const &mul) const
    { return Vector3D(this->x * mul, this->y * mul, this->z * mul); }
    Vector3D &Vector3D::operator*=(double const &mul)
    { this->x *= mul; this->y *= mul; this->z *= mul; return *this; }

    Vector3D Vector3D::operator/(Vector3D const &vect) const
    { return Vector3D(this->x / vect.x, this->y / vect.y, this->z / vect.z); }
    Vector3D &Vector3D::operator/=(Vector3D const &vect)
    { this->x /= vect.x; this->y /= vect.y; this->z /= vect.z; return *this; }
    Vector3D Vector3D::operator/(double const &div) const
    { return Vector3D(this->x / div, this->y / div, this->z / div); }
    Vector3D &Vector3D::operator/=(double const &div)
    { this->x /= div; this->y /= div; this->z /= div; return *this; }

} // namespace rt
