/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <iostream>
#include <cmath>
#include <vector>
#include <memory>

#include <Scene.hpp>

#include "RayConfig.hpp"
#include "PrimitiveFactory.hpp"

#define BIGGEST(v1, v2) v1 > v2 ? v1 : v2

namespace rt
{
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

void rayTracer(char *filepath)
{
    HittableVector hittables;
    LightVector lights;
    rt::Camera cam;
    {
        RayConfig rconf(filepath);
        hittables = rconf.readPrimitives();
        lights = rconf.readLights();
        cam = rconf.readCamera();
    }

    rt::Scene scene(hittables, lights, cam);

    rt::print(scene);
}
