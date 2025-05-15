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
#include <unistd.h>

#include <Scene.hpp>

#include "RayConfig.hpp"

#include "PrimitiveFactory.hpp"

#define ERROR_MARGIN 1.0e-7
#define IS_CLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN
#define BIGGEST(v1, v2) v1 > v2 ? v1 : v2

namespace rt
{

    bool isBlocked(const Scene &scene, const Ray &shadowRay,
        const std::unique_ptr<rt::Hittable> &obj, std::unique_ptr<PointLight> &light)
    {
        for (auto &otherObj: scene.objs) {
            if (otherObj->color == obj->color
                && otherObj->origin == obj->origin) {
                continue;
            }
            Point blockPoint;
            if (otherObj->hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light->origin).length() < shadowRay.direction.length()
                && IS_CLOSE(shadowRay.direction.normalize(), Vector(blockPoint - light->origin).normalize())) {
                return true;
            }
        }
        return false;
    }

    void setColorBrightness(Color &color, const Point &hPoint,
        const Scene &scene, const std::unique_ptr<rt::Hittable> &obj)
    {
        Color lightColor;
        AmbiantLight ambiantLight(0.1, {255, 255, 255});
        
        for (const std::unique_ptr<LightSource> &light: scene.lights) {
            lightColor += light->getLightColor(scene, hPoint, obj);
        }
        lightColor += ambiantLight.color * ambiantLight.brightness;
        lightColor.clamp();
        color *= lightColor;
    }

    void print(Scene &scene)
    {
        double height = scene.cam.screen.height.length();
        double width = scene.cam.screen.width.length();
        size_t index = 0;
        bool hasHit = false;
        Point firstHPoint;

        std::cout << "P3" << std::endl;
        std::cout << width << " " << height << std::endl;
        std::cout << "255" << std::endl;
        for (double y = 0; y < height; y += 1) {
            for (double x = 0; x < width ; x += 1) {
                Ray camRay = scene.cam.ray(x, y, width, height);
                hasHit = false;
                // calcul de la couleur du pixel
                double vecLenght = 0;
                Color color;
                for (size_t i = 0; i < scene.objs.size(); ++i) {
                    Point hPoint;
                    if (scene.objs[i]->hits(camRay, hPoint, 2)
                    && IS_CLOSE(camRay.direction.normalize(), Vector(hPoint - scene.cam.origin).normalize())) {
                        if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                            color = scene.objs[i]->color;
                            index = i;
                            hasHit = true;
                            firstHPoint = hPoint;
                            vecLenght =  Vector(hPoint - scene.cam.origin).length();
                        }
                    }
                }
                if (hasHit) {
                    setColorBrightness(color, firstHPoint, scene, scene.objs[index]);
                }
                std::cout << color << std::endl;
            }
        }
    }
}

bool checkArgs(int argc, char **argv) {
    if (argc < 2 || access(argv[1], F_OK) == -1 ||
        std::string(argv[1]) == "-help") {
        std::cout << "USAGE: ./raytracer <SCENE_FILE>" << std::endl
        << "  SCENE_FILE: scene configuration" << std::endl;
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    if (!checkArgs(argc, argv))
        return 84;
    RayConfig rconf(argv[1]);
    auto v = rconf.readPrimitives();
    auto l = rconf.readLights();
    // auto c = rconf.readCamera();

    rt::Screen rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    rt::Point origin(0, 0, 0);
    rt::Camera cam(origin, rec);

    rt::Scene scene(v, l, cam);
    rt::print(scene);
    return 0;
}
