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
                r(r/255.0), g(g/255.0), b(b/255.0), a(a/255.0) { clamp(); }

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

            OP(+, Color, float) { return Color(r + var, g + var, b + var, a); }
            OPEQ(+=, Color, float) { r += var; g += var; b += var; return *this; }
            OP(-, Color, float) { return Color(r - var, g - var, b - var, a); }
            OPEQ(-=, Color, float) { r -= var; g -= var; b -= var; return *this; }
            OP(*, Color, float) { return Color(r * var, g * var, b * var, a); }
            OPEQ(*=, Color, float) { r *= var; g *= var; b *= var; return *this; }
            OP(/, Color, float) { return Color(r / var, g / var, b / var, a); }
            OPEQ(/=, Color, float) { r /= var; g /= var; b /= var; return *this; }

            OP(*, Color, Color)
            { return Color( (r * var.r) / 255.0, (g * var.g) / 255.0, (b * var.b) / 255.0, a); }
            OP(+, Color, Color)
            { return Color( (r + var.r) / 255.0, (g + var.g) / 255.0, (b + var.b) / 255.0, a); }
            OP(/, Color, Color)
            { return Color( (r / var.r) / 255.0, (g / var.g) / 255.0, (b / var.b) / 255.0, a); }
            OP(-, Color, Color)
            { return Color( (r - var.r) / 255.0, (g - var.g) / 255.0, (b - var.b) / 255.0, a); }

            OPEQ(+=, Color, Color)
            { r = (r + var.r) / 255.0; g = (g + var.g) / 255.0; b = (b + var.b) / 255.0; return *this; }
            OPEQ(*=, Color, Color)
            { r = (r * var.r) / 255.0; g = (g * var.g) / 255.0; b = (b * var.b) / 255.0; return *this; }
            OPEQ(-=, Color, Color)
            { r = (r - var.r) / 255.0; g = (g - var.g) / 255.0; b = (b - var.b) / 255.0; return *this; }
            OPEQ(/=, Color, Color)
            { r = (r / var.r) / 255.0; g = (g / var.g) / 255.0; b = (b / var.b) / 255.0; return *this; }

            bool operator==(const Color &value) const {
                return r == value.r && g == value.g && b == value.b;
            }

            friend std::ostream &operator<<(std::ostream &stream, const rt::Color &color) {
                return stream << (int)(color.r * 255) << " " << (int)(color.g * 255) << " " << (int)(color.b * 255);
            }
    };
}
