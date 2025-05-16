/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#pragma once

#include "IAObject.hpp"
#include <iostream>
#include <ostream>

namespace rt {
    class Color {
        public:
            Color(const double &r, const double &g, const double &b, const double &a = 255):
                r(r), g(g), b(b), a(a) { this->clamp(); }

            Color(): r(0), g(0), b(0), a(1) {}

            double r, g, b, a;

            void clamp(double minVal = 0.0, double maxVal = 1.0) {
                this->r = std::max(minVal, std::min(this->r, maxVal));
                this->g = std::max(minVal, std::min(this->g, maxVal));
                this->b = std::max(minVal, std::min(this->b, maxVal));
                this->a = std::max(minVal, std::min(this->a, maxVal));
            }

            double operator[](int value) {
                switch (value) {
                    case 0: return this->r;
                    case 1: return this->g;
                    case 2: return this->b;
                    case 3: return this->a;
                    default: return -1;
                }
            }

            OP(+, Color, double) { return Color(r + var, g + var, b + var, a); }
            OPEQ(+=, Color, double) { r += var; g += var; b += var; return *this; }
            OP(-, Color, double) { return Color(r - var, g - var, b - var, a); }
            OPEQ(-=, Color, double) { r -= var; g -= var; b -= var; return *this; }
            OP(*, Color, double) { return Color(r * var, g * var, b * var, a); }
            OPEQ(*=, Color, double) { r *= var; g *= var; b *= var; return *this; }
            OP(/, Color, double) { return Color(r / var, g / var, b / var, a); }
            OPEQ(/=, Color, double) { r /= var; g /= var; b /= var; return *this; }

            OP(*, Color, Color)
            { return Color( (r * var.r), (g * var.g), (b * var.b), a); }
            OP(+, Color, Color)
            { return Color( (r + var.r), (g + var.g), (b + var.b), a); }
            OP(/, Color, Color)
            { return Color( (r / var.r), (g / var.g), (b / var.b), a); }
            OP(-, Color, Color)
            { return Color( (r - var.r), (g - var.g), (b - var.b), a); }

            OPEQ(+=, Color, Color)
            { r = (r + var.r); g = (g + var.g); b = (b + var.b); return *this; }
            OPEQ(*=, Color, Color)
            { r = (r * var.r); g = (g * var.g); b = (b * var.b); return *this; }
            OPEQ(-=, Color, Color)
            { r = (r - var.r); g = (g - var.g); b = (b - var.b); return *this; }
            OPEQ(/=, Color, Color)
            { r = (r / var.r); g = (g / var.g); b = (b / var.b); return *this; }

            bool operator==(const Color &value) const {
                return r == value.r && g == value.g && b == value.b;
            }

            friend std::ostream &operator<<(std::ostream &stream, const rt::Color &color) {
                return stream << (int)(color.r * 255) << " " << (int)(color.g * 255) << " " << (int)(color.b * 255);
            }
    };
}
