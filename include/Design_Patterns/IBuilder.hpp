/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IBuilder
*/

#ifndef IBUILDER_HPP_
#define IBUILDER_HPP_

#include <vector>

class IBuilder {
    public :
        virtual void reset() = 0;
        virtual void setOrigin(const std::vector<double> &v) = 0;
        virtual void setColor(const std::vector<double> &v) = 0;
};

#endif /* !IBUILDER_HPP_ */
