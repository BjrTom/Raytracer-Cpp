/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** IBuilder
*/

#pragma once

#include <vector>

#include <memory>
#include "Exceptions.cuh"

#define CHECK_SIZE(vec, s) if (vec.size() != int(s)) throw ParseError("Invalid Number of arguments");

class IBuilder {
    public :
        virtual void reset() = 0;
        virtual void setColor(const std::vector<double> &v) = 0;
};
