/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Color
*/

#ifndef COLOR_HPP_
#define COLOR_HPP_

namespace rt
{
    class Color {
        public:
            Color(): r(0), g(0), b(0), a(255) {}
            Color(const int &r, const int &g, const int &b, const int &a = 255)
                : r(r), g(g), b(b), a(a) {}

        int r, g, b, a;

        int operator[](int value) {
            switch (value) {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return -1;
        }}
    };
} // namespace rt


#endif /* !COLOR_HPP_ */
