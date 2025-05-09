/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#ifndef COLOR_HPP_
#define COLOR_HPP_

namespace rt {
    class Color {
        public:
            Color(const double &r, const double &g, const double &b, const double &a = 255)
                : r(r), g(g), b(b), a(a) {}
            Color()
                : r(0), g(0), b(0), a(255) {}

        double r, g, b, a;

        double operator[](int value) {
            switch (value) {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return -1;
        }}

        Color operator*(float value) {
            return Color(r * value, g * value, b * value);
        }

        Color &operator*=(float value) {
            r *= value;
            g *= value;
            b *= value;
            return *this;
        }
    };
}

#endif /* !COLOR_HPP_ */
