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
                : r(0), g(0), b(0), a(255) {} // Black
                // : r(119), g(158), b(219), a(255) {} // Light Blue | //! TO FIX


        double r, g, b, a;

        double operator[](const int value) const {
            switch (value) {
            case 0: return r;
            case 1: return g;
            case 2: return b;
            case 3: return a;
            default: return -1;
        }}

        Color operator*(float value) const {
            return {r * value, g * value, b * value};
        }

        Color &operator*=(float value) {
            r *= value;
            g *= value;
            b *= value;
            return *this;
        }

        bool operator==(const Color &value) const {
            return (this->r == value.r && this->g == value.g && this->b == value.b);
        }

        friend std::ostream &operator<<(std::ostream &stream, const rt::Color &color) {
            return stream << color.r << " " << color.g << " " << color.b;
        }
    };
}


#endif /* !COLOR_HPP_ */
