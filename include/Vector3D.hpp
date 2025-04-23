/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Vector3D
*/

#ifndef VECTOR3D_HPP_
#define VECTOR3D_HPP_

#define OP(sign, ret, type) ret operator sign(type const &var) const;
#define OPEQ(sign, ret, type) ret &operator sign(type const &var);

namespace Math
{
    class Vector3D
    {
    public:
        Vector3D() : x(0), y(0), z(0) {}
        Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
        ~Vector3D() = default;

        OP(+, Vector3D, Vector3D) OPEQ(+=, Vector3D, Vector3D)
        OP(-, Vector3D, Vector3D) OPEQ(-=, Vector3D, Vector3D)
        OP(*, Vector3D, Vector3D) OPEQ(*=, Vector3D, Vector3D)
            OP(*, Vector3D, double) OPEQ(*=, Vector3D, double)
        OP(/, Vector3D, Vector3D) OPEQ(/=, Vector3D, Vector3D)
            OP(/, Vector3D, double) OPEQ(/=, Vector3D, double)

        double length() const;
        double dot(Vector3D const &vect) const;

        double x;
        double y;
        double z;
    };
} // namespace Math

#endif /* !VECTOR3D_HPP_ */
