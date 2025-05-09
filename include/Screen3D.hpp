/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Rectangle3D
*/

#pragma once

#include "IAObject3D.hpp"

#define WIDTH 150
#define HEIGHT 75

namespace rt
{
    class Screen3D: virtual public AObject3D {
    public:
        Screen3D(): AObject3D() {}
        Screen3D(const Point &origin, const Vector &width, const Vector &height):
            AObject3D(origin), width(width), height(height) {}
        ~Screen3D() override {}

        bool hits(const Ray3D &, Point &, int) const override { return false; }
        void transform(const Vector &) override {}
        void rotate(const Vector &) override {}

        // Point pointAt(double u, double v)
        // { 
            
        //     return this->origin + (this->width * u + this->height * v);
        // }

        Point pointAt(double u, double v)
        {
            // std::cerr << "u = " << u << std::endl;
            // std::cerr << "v = " << v << std::endl;
        
            // std::cerr << "origin = (" << this->origin.x << ", " << this->origin.y << ", " << this->origin.z << ")" << std::endl;
            // std::cerr << "width  = (" << this->width.x << ", " << this->width.y << ", " << this->width.z << ")" << std::endl;
            // std::cerr << "height = (" << this->height.x << ", " << this->height.y << ", " << this->height.z << ")" << std::endl;
        
            Point wu = (this->width * u) / (double)WIDTH;
            Point hv = (this->height * v) / (double)HEIGHT;
        
            // std::cerr << "width * u  = (" << wu.x << ", " << wu.y << ", " << wu.z << ")" << std::endl;
            // std::cerr << "height * v = (" << hv.x << ", " << hv.y << ", " << hv.z << ")" << std::endl;
        
            Point sum = wu + hv;
            // std::cerr << "sum = width * u + height * v = (" << sum.x << ", " << sum.y << ", " << sum.z << ")" << std::endl;
        
            Point result = this->origin + sum;
            // std::cerr << "result = origin + sum = (" << result.x << ", " << result.y << ", " << result.z << ")" << std::endl;
        
            return result;
        }
    
        
        Vector width;
        Vector height;
    };
}
