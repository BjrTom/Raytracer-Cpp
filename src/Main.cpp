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

#include "Camera.hpp"
#include "Point.hpp"
#include "Vector.hpp"
#include "Plane.hpp"
#include "Ray3D.hpp"
#include "Sphere3D.hpp"
#include "Triangle3D.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"
#include "Scene.hpp"
#include "RayConfig.hpp"
#include "Hittable.hpp"

#include "PrimitiveFactory.hpp"

#define ERROR_MARGIN 0.1

namespace rt
{

    bool isBlocked(const Scene &scene, Ray3D &shadowRay,
        const std::unique_ptr<rt::Hittable> &obj, std::unique_ptr<LightSource> &light)
    {
        for (std::unique_ptr<Hittable> &otherObj: scene.objs) {
            if (otherObj->color == obj->color
                && otherObj->origin == obj->origin) {
                continue;
            }
            Point blockPoint;
            if (otherObj->hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light->origin).length() < shadowRay.direction.length())
                return true;
        }
        return false;
    }

    void setColorBrightness(Color &color, const Point &hPoint,
        const Scene &scene, const std::unique_ptr<rt::Hittable> &obj, double ambiantLight)
    {
        float pixelBrightness = ambiantLight;
        double incidence = 0;

        for (std::unique_ptr<LightSource> &light: scene.lights) {
            Vector shadowVec = hPoint - light->origin;
            Ray3D shadowRay(light->origin, shadowVec);
            Point lightHPoint;
            if (not obj->hits(shadowRay, lightHPoint, 2))
                return;
            if (std::abs(hPoint.x - lightHPoint.x) < ERROR_MARGIN
                && std::abs(hPoint.y - lightHPoint.y) < ERROR_MARGIN
                && std::abs(hPoint.z - lightHPoint.z) < ERROR_MARGIN) {
                if (not isBlocked(scene, shadowRay, obj, light)) {
                    incidence = obj->getNormal(hPoint).getIncidence(shadowVec) - 90;
                    pixelBrightness = light->brightness * (incidence / 90) > pixelBrightness
                        ? light->brightness * (incidence / 90) : pixelBrightness;
                }
            }
        }
        color *= pixelBrightness;
    }

    void print(Scene &scene)
    {
        float ambiant_light = 0.30;
        double height = scene.cam.screen.height.y;
        double width = scene.cam.screen.width.x;
        size_t index = 0;
        bool hasHit = false;
        Point firstHPoint;

        std::cout << "P3" << std::endl;
        std::cout << width << " " << height << std::endl;
        std::cout << "255" << std::endl;
        for (double y = height; y > 0; y -= 1) {
            for (double x = 0; x < width ; x += 1) {
                Ray3D camRay = scene.cam.ray(x, y, width, height);
                // calcul de la couleur du pixel
                double vecLenght = 0;
                Color color;
                for (size_t i = 0; i < scene.objs.size(); ++i) {
                    Point hPoint;
                    if (scene.objs[i]->hits(camRay, hPoint, 2)) {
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
    const auto &p = rconf.readPrimitives();

    for (auto &i : p) {
        std::cout << i->color.r << "," << i->color.g << "," << i->color.b << std::endl;
    }
    // std::vector<std::unique_ptr<rt::Hittable>> objs;
    // std::vector<std::unique_ptr<rt::LightSource>> lights;
    // rt::Screen3D rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    // rt::Point origin(0, 0, 0);
    // rt::Camera cam(origin, rec);
    // rt::Point a(-50, -50, 300);
    // rt::Point b(50, -50, 100);
    // rt::Point c(0, 50, 100);
    // rt::Color color(255, 0, 0);

    // std::unique_ptr<rt::Hittable> triangle = std::make_unique<rt::Triangle3D>(a, b, c, color);
    // objs.push_back(std::move(triangle));

    // try {
    //     rconf.readSpheres(objs);
    // } catch (libconfig::SettingNotFoundException &e) {
    //     std::cerr << "No spheres" << e.what() << std::endl;
    // }
    // try {
    //     rconf.readPlans(objs);
    // } catch (libconfig::SettingNotFoundException &e) {
    //     std::cerr << "No Plans " << e.what() << std::endl;
    // }
    // try {
    //     rconf.readLights(lights);
    // } catch (libconfig::SettingNotFoundException &e) {
    //     std::cerr << "No Lights " << e.what() << std::endl;
    // }
    // try {
    //     cam = rconf.readCamera();
    // } catch (libconfig::SettingNotFoundException &e) {
    //     std::cerr << "No Cam " << e.what() << std::endl;
    // }
    // rt::Scene scene(objs, lights, cam);
    // rt::print(scene);
    return 0;
}
