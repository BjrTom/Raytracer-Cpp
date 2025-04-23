/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#ifndef POINT3D_HPP_
#define POINT3D_HPP_

#include "Vector3D.hpp"

namespace Math
{
    class Point3D : public AObject3D
    {
    public:
        Point3D() : AObject3D() {}
        Point3D(Vector3D const &v) : AObject3D(v.x, v.y, v.z) {}
        Point3D(double x, double y, double z) : AObject3D(x, y, z) {}
        ~Point3D() override {};

        // OPERATORS
        OP(+, Point3D, Vector3D) OPEQ(+=, Point3D, Vector3D)

        OP(-, Vector3D, Point3D)
    };
} // namespace Math


#endif /* !POINT3D_HPP_ */
