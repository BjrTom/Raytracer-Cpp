/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <iostream>
#include <cmath>
#include <vector>
#include <memory>

#include "Camera.hpp"
#include "Point.hpp"
#include "Vector.hpp"
#include "Ray3D.hpp"
#include "Sphere3D.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"

namespace rt
{
    void setColorBrightness(Color &color, Point &hPoint,
        std::vector<std::unique_ptr<IObject3D>> &objs,
        std::vector<LightSource> &lights, double ambiantLight)
    {
        for (std::unique_ptr<IObject3D> &obj: objs) {
            for (LightSource &light: lights) {
                Vector shadowVec = light.origin - hPoint;
                Ray3D shadowRay(hPoint, shadowVec);
                Point lightHPoint = obj->hits(shadowRay, 1);
                if (std::abs(hPoint.x - lightHPoint.x) < 1
                    && std::abs(hPoint.y - lightHPoint.y) < 1
                    && std::abs(hPoint.z - lightHPoint.z) < 1) {
                    color *= ambiantLight;
                } else {
                    color *= light.brightness;
                }
            }
        }
    }

    void print()
    {
        Sphere3D s(Point(0, 0, 100), 10, (Color){255, 0, 0});
        Screen3D rec({-100, -50, 300}, {200, 0, 0}, {0, 100, 0});
        Point origin;
        Camera cam(origin, rec);
        LightSource light(Point(0, 0, 200), Color{255, 255, 255}, 0.9);
        float ambiant_light = 0.3;

        std::vector<std::unique_ptr<IObject3D>> objs;
        objs.push_back(std::unique_ptr<IObject3D>(new Sphere3D(Point(0, 0, 100), 10, (Color){255, 0, 0})));
        std::vector<LightSource> lights = {light};
        std::cout << "P3" << std::endl;
        std::cout << WIDTH << " " << HEIGHT << std::endl;
        std::cout << "255" << std::endl;
        for (double y = 0; y < HEIGHT; y += 1) {    
            for (double x = 0; x < WIDTH; x += 1) {
                Ray3D camRay = cam.ray(x, y);
                // calcul de la couleur du pixel
                Point hPoint = s.hits(camRay, 1);
                Color color;
                if (not hPoint.isZero()) {
                    color = s.color;
                    setColorBrightness(color, hPoint, objs, lights, ambiant_light);
                }
                std::cout << (int)color[0] << " " << (int)color[1] << " " << (int)color[2] << std::endl;
            }
        }
    }
}

int main()
{
    rt::print();
    return 0;
}
