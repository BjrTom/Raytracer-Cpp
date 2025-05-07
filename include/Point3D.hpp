/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Point3D
*/

#ifndef POINT3D_HPP_
#define POINT3D_HPP_

#include "Vector3D.hpp"

namespace rt
{
    class Point3D : public AObject3D
    {
    public:
        Point3D() : AObject3D() {}
        Point3D(AObject3D const &o) : AObject3D(o) {}
        Point3D(double x, double y, double z) : AObject3D(x, y, z) {}
        ~Point3D() override {};

        // OPERATORS
        OP(+, Point3D, Vector3D)
        OP(-, Point3D, Vector3D)
        OP(*, Point3D, Vector3D)


        bool isZero();
    };
} // namespace rt


#endif /* !POINT3D_HPP_ */
