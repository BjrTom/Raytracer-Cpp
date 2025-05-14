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
#include "Cylinder3D.hpp"
#include "Sphere3D.hpp"
#include "Triangle3D.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"
#include "Scene.hpp"
#include "RayConfig.hpp"
#include "Hittable.hpp"

#define ERROR_MARGIN 0.1
#define ISCLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN
#define BIGGEST(v1, v2) v1 > v2 ? v1 : v2

namespace rt
{

    bool isBlocked(const Scene &scene, const Ray3D &shadowRay,
        const std::unique_ptr<rt::Hittable> &obj, std::unique_ptr<LightSource> &light)
    {
        for (std::unique_ptr<Hittable> &otherObj: scene.objs) {
            if (otherObj->getColor() == obj->getColor()
                && otherObj->getOrigin() == obj->getOrigin()) {
                continue;
            }
            Point blockPoint;
            if (otherObj->hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light->getOrigin()).length() < shadowRay.direction.length()
                && ISCLOSE(shadowRay.direction.normalize(), Vector(blockPoint - light->getOrigin()).normalize())) {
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

        for (std::unique_ptr<LightSource> &light: scene.lights) {
            Vector shadowVec = hPoint - light->getOrigin();
            Ray3D shadowRay(light->getOrigin(), shadowVec);
            Point lightHPoint;

            if (not obj->hits(shadowRay, lightHPoint, 2))
                continue;
            if (not isBlocked(scene, shadowRay, obj, light)
                && ISCLOSE(hPoint, lightHPoint)) {
                Vector normal = obj->getNormal(hPoint);
                if ((Vector(obj->getOrigin() + normal) - shadowRay.getOrigin()).length() > (Vector(obj->getOrigin() - normal) - shadowRay.getOrigin()).length())
                    normal *= -1; 
                incidence = std::abs(obj->getNormal(hPoint).getIncidence(shadowVec) - 90);
                // std::cerr << "Incindence = " << incidence << std::endl;
                pixelBrightness = light->brightness * (incidence / 90) > pixelBrightness
                    ? light->brightness * (incidence / 90) : pixelBrightness;
            }
        }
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
                Ray3D camRay = scene.cam.ray(x, y, width, height);
                hasHit = false;
                // calcul de la couleur du pixel
                double vecLenght = 0;
                Color color;
                for (size_t i = 0; i < scene.objs.size(); ++i) {
                    Point hPoint;
                    if (scene.objs[i]->hits(camRay, hPoint, 2)
                    && ISCLOSE(camRay.direction.normalize(), Vector(hPoint - scene.cam.origin).normalize())) {
                        if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                            color = scene.objs[i]->getColor();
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
    std::vector<std::unique_ptr<rt::LightSource>> lights;
    std::vector<std::unique_ptr<rt::Hittable>> objs;

    rt::Camera cam;

    rt::Point a(-50, -50, 100);
    rt::Point b(50, -50, 100);
    rt::Point c(0, 50, 100);
    rt::Color color(255, 0, 0);
    rt::Triangle3D triangle = rt::Triangle3D(a, b, c, color);
    triangle.rotate({0, 1, 0}, 90);
    // objs.push_back(std::make_unique<rt::Triangle3D>(triangle));

    rt::Cylinder cylinder = rt::Cylinder({10, -30, 10}, 10, 30, {60, 255, 60}, {0, 1, 0});
    objs.push_back(std::make_unique<rt::Cylinder>(cylinder));

    try {
        rconf.readSpheres(objs);
    } catch (libconfig::SettingNotFoundException &e) {
        std::cerr << "No spheres" << e.what() << std::endl;
    }
    try {
        rconf.readPlans(objs);
    } catch (libconfig::SettingNotFoundException &e) {
        std::cerr << "No Plans " << e.what() << std::endl;
    }
    try {
        rconf.readLights(lights);
    } catch (libconfig::SettingNotFoundException &e) {
        std::cerr << "No Lights " << e.what() << std::endl;
    }
    try {
        cam = rconf.readCamera();
    } catch (libconfig::SettingNotFoundException &e) {
        std::cerr << "No Cam " << e.what() << std::endl;
    }
    rt::Scene scene(objs, lights, cam);
    rt::print(scene);
    return 0;
}
