/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once

#include <ostream>

namespace rt {
    class Color {
    public:
        __host__ __device__ Color(): r(0), g(0), b(0), a(255) {} // Black
        __host__ __device__ Color(const double &r, const double &g, const double &b, const double &a = 255):
            r(r), g(g), b(b), a(a) {}
            // : r(119), g(158), b(219), a(255) {} // Light Blue | //! TO FIX

        double r, g, b, a;

        __host__ __device__ double operator [](int value)
        {
            switch (value) {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return -1;
        }}

        __host__ __device__ Color operator *(double value)
        { return Color(r * value, g * value, b * value); }

        __host__ __device__ Color &operator *=(double value)
        {
            r *= value;
            g *= value;
            b *= value;
            return *this;
        }

        __host__ __device__ bool operator ==(const Color &value) const
        { return (this->r == value.r && this->g == value.g && this->b == value.b); }

        friend std::ostream &operator <<(std::ostream &stream, const rt::Color &color)
        { return stream << color.r << " " << color.g << " " << color.b; }
    };
}
