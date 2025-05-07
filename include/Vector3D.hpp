/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#ifndef VECTOR3D_HPP_
#define VECTOR3D_HPP_

#include "IAObject3D.hpp"

namespace rt
{
    class Vector3D : public AObject3D
    {
    public:
        Vector3D() : AObject3D() {}
        Vector3D(AObject3D const &o) : AObject3D(o) {}
        Vector3D(double x, double y, double z) : AObject3D(x, y, z) {}

        // FUNCTIONS
        double length() const;
        double dot(Vector3D const &vect) const;
        Vector3D normalize();

        // OPERATORS
        OP(+, Vector3D, Vector3D) OPEQ(+=, Vector3D, Vector3D)
        OP(-, Vector3D, Vector3D) OPEQ(-=, Vector3D, Vector3D)
        OP(*, Vector3D, Vector3D) OPEQ(*=, Vector3D, Vector3D)
            OP(*, Vector3D, double) OPEQ(*=, Vector3D, double)
        OP(/, Vector3D, Vector3D) OPEQ(/=, Vector3D, Vector3D)
            OP(/, Vector3D, double) OPEQ(/=, Vector3D, double)
    };
} // namespace rt

#endif /* !VECTOR3D_HPP_ */
