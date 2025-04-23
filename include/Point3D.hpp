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
    class Point3D
    {
    public:
        Point3D(): x(0), y(0), z(0) {}
        Point3D(double x, double y, double z): x(x), y(y), z(z) {}
        ~Point3D() = default;

        OP(+, Point3D, Vector3D) OPEQ(+=, Point3D, Vector3D)

        double x;
        double y;
        double z;
    };
} // namespace Math


#endif /* !POINT3D_HPP_ */
