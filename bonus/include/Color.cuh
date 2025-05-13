/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once

#include <ostream>

namespace rt
{
    class Color {
    public:
        __device__ __host__ Color(const double &r, const double &g, const double &b, const double &a = 255):
            r(r), g(g), b(b), a(a) {}
        __device__ __host__ Color(): r(0), g(0), b(0), a(255) {}

        double operator[](int value) {
            switch (value) {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return -1;
        }}

        __device__ Color operator*(float value)
        { return Color(r * value, g * value, b * value); }

        __device__ Color &operator*=(float value) {
            r *= value;
            g *= value;
            b *= value;
            return *this;
        }

        __device__ bool operator==(const Color &value) const
        { return (this->r == value.r && this->g == value.g && this->b == value.b); }

        friend std::ostream &operator<<(std::ostream &stream, const rt::Color &color)
        { return stream << color.r << " " << color.g << " " << color.b; }

        double r, g, b, a;
    };
}
