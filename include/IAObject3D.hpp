/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IAObject3D
*/

#ifndef IAOBJECT3D_HPP_
#define IAOBJECT3D_HPP_

#include <array>

#define OP(sign, ret, type) ret operator sign(type const &var) const;
#define OPEQ(sign, ret, type) ret &operator sign(type const &var);

namespace rt
{
    using Color = std::array<short, 3>;


    class IObject3D {
        public:
            virtual ~IObject3D() = default;

    };

    class AObject3D : virtual public IObject3D {
        protected:
            AObject3D(): x(0), y(0), z(0) {}
            AObject3D(AObject3D const &obj): x(obj.x), y(obj.y), z(obj.z) {}
            AObject3D(double x, double y, double z): x(x), y(y), z(z) {}
            AObject3D &operator=(AObject3D const &obj)
            { this->x = obj.x; this->y = obj.y; this->z = obj.z; return *this; }

        public:
            double x;
            double y;
            double z;
    };
} // namespace rt


#endif /* !IAOBJECT3D_HPP_ */
