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

#include "RayConfig.hpp"

namespace rt
{
    void setColorBrightness(Color &color, Point &hPoint,
        std::vector<std::unique_ptr<IObject3D>> &objs,
        std::vector<LightSource> &lights, double ambiantLight)
    {
        for (std::unique_ptr<IObject3D> &obj: objs) {
            for (LightSource &light: lights) {
                Vector shadowVec = hPoint - light.origin;
                Ray3D shadowRay(light.origin, shadowVec);
                Point lightHPoint;
                if (not obj->hits(shadowRay, lightHPoint, 2))
                    return;
                if (std::abs(hPoint.x - lightHPoint.x) < 0.2
                    && std::abs(hPoint.y - lightHPoint.y) < 0.2
                    && std::abs(hPoint.z - lightHPoint.z) < 0.2) {
                    std::cerr << "hPoint: " << hPoint.x << ", " <<  hPoint.y << ", " << hPoint.z << std::endl;
                    std::cerr << "shadowVec: " << shadowVec.x << ", " <<  shadowVec.y << ", " << shadowVec.z << std::endl;
                    std::cerr << "lightHPoint: " << lightHPoint.x << ", " <<  lightHPoint.y << ", " << lightHPoint.z << std::endl;
                    std::cerr << std::endl << std::endl;
                    color *= light.brightness;
                } else {
                    color *= ambiantLight;
                }
            }
        }
    }

    void print()
    {
        Sphere3D s(Point(0, 0, 100), 10, (Color){255, 0, 0});
        Screen3D rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
        Point origin(0, 0, 0);
        Camera cam(origin, rec);
        LightSource light(Point(50, -70, 200), Color{255, 255, 255}, 1);
        LightSource light2(Point(-50, 70, 200), Color{255, 255, 255}, 1);
        float ambiant_light = 0.2;

        std::vector<std::unique_ptr<IObject3D>> objs;
        objs.push_back(std::make_unique<Sphere3D>(Point(0, 0, 100), 10, (Color){255, 0, 0}));
        std::vector<LightSource> lights = {light, light2};
        std::cout << "P3" << std::endl;
        std::cout << WIDTH << " " << HEIGHT << std::endl;
        std::cout << "255" << std::endl;
        for (double y = HEIGHT; y > 0; y -= 1) {
            for (double x = 0; x < WIDTH; x += 1) {
                Ray3D camRay = cam.ray(x, y);
                // calcul de la couleur du pixel
                Point hPoint;
                Color color;
                if (s.hits(camRay, hPoint, 2)) {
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
    RayConfig rconf("config/subjectScene.cfg");
    try {
        auto sp = rconf.readSpheres();
        for (auto i: sp)
        std::cout << "Sphere " << i.origin.x << " " << i.origin.y << " " << i.origin.z << " of radius " << i.radius << std::endl;
    } catch (libconfig::SettingNotFoundException &e) {
        std::cout << "No spheres" << e.what() << std::endl;
    }
    try {
        auto sp = rconf.readLights();
        for (auto i: sp)
        std::cout << "light " << i.origin.x << " " << i.origin.y << " " << i.origin.z << std::endl;
    } catch (libconfig::SettingNotFoundException &e) {
        std::cout << "No Lights " << e.what() << std::endl;
    }
    // rt::print();
    return 0;
}
