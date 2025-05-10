/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject
*/

#include <iostream>
#include <cmath>
#include "Vector.hpp"
#include "Point.hpp"

namespace rt {

    AObject AObject::round() const
    { return AObject(std::round(this->x), std::round(this->y), std::round(this->z)); }
}
