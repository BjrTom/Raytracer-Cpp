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

#define ERROR_MARGIN 0.1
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
                // std::cerr << "Blocked by obj: " << otherObj->getOrigin() << " at hPoint : " << blockPoint << std::endl;
                return true;
            }
        }
        return false;
    }

    void setColorBrightness(Color &color, const Point &hPoint,
        const Scene &scene, const std::unique_ptr<rt::Hittable> &obj, double ambiantLight)
    {
        float pixelBrightness = ambiantLight;
        double incidence = 0;

        (void)incidence;
        (void)hPoint;
        (void)scene;
        (void)obj;
        // for (std::unique_ptr<LightSource> &light: scene.lights) {
        //     Vector shadowVec = hPoint - light->origin;
        //     Ray shadowRay(light->origin, shadowVec);
        //     Point lightHPoint;

        //     if (not obj->hits(shadowRay, lightHPoint, 2))
        //         continue;
        //     if (not isBlocked(scene, shadowRay, obj, light)
        //         && IS_CLOSE(hPoint, lightHPoint)) {
        //         Vector normal = obj->getNormal(hPoint);
        //         if ((Vector(obj->origin + normal) - shadowRay.origin).length()
        //             > (Vector(obj->origin - normal) - shadowRay.origin).length())
        //             normal *= -1;
        //         incidence = std::abs(obj->getNormal(hPoint).getIncidence(shadowVec) - 90);
        //         // std::cerr << "Incindence = " << incidence << std::endl;
        //         pixelBrightness = light->brightness * (incidence / 90) > pixelBrightness
        //             ? light->brightness * (incidence / 90) : pixelBrightness;
        //     }
        // }
        color *= BIGGEST(pixelBrightness, ambiantLight);
    }

    void print(Scene &scene)
    {
        float ambiant_light = 0.30;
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
                // std::cerr << "y: " << y << " x: " << x << std::endl;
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
                    setColorBrightness(color, firstHPoint, scene, scene.objs[index], ambiant_light);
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
    auto c = rconf.readCamera();

    rt::Scene scene(v, l, c);

    (void)scene;
    std::cout << "objects :" << std::endl;
    for (auto &i : v) {
        std::cout << i->color.r << "," << i->color.g << "," << i->color.b << std::endl;
    }
    std::cout << "lights :" << std::endl;
    for (auto &l : scene.lights) {
        std::cout << l->color.r << "," << l->color.g << "," << l->color.b << std::endl;
    }
    // std::vector<std::unique_ptr<rt::Hittable>> objs;
    // std::vector<std::unique_ptr<rt::PointLight>> lights;
    // rt::Screen rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    // rt::Point origin(0, 0, 0);
    // rt::Camera cam(origin, rec);
    // rt::Point a(-50, -50, 300);
    // rt::Point b(50, -50, 100);
    // rt::Point c(0, 50, 100);
    // rt::Color color(255, 0, 0);

    // std::unique_ptr<rt::Hittable> triangle = std::make_unique<rt::Triangle>(a, b, c, color);
    // objs.push_back(std::move(triangle));

    // rt::Scene scene(objs, lights, cam);
    // rt::print(scene);
    return 0;
}
