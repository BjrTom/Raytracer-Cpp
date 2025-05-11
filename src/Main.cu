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

#include "Camera.cuh"
#include "Point.cuh"
#include "Vector.cuh"
#include "Plane.cuh"
#include "Ray3D.cuh"
#include "Sphere3D.cuh"
#include "Rectangle3D.cuh"
#include "Light.cuh"
#include "Hittable.cuh"
#include "RayConfig.cuh"

#define ERROR_MARGIN 0.1

namespace rt
{
    typedef struct scene_s {
        std::vector<Hittable *> &objs;
        std::vector<LightSource *> &lights;
        Camera &cam;
    } scene_t;

    __device__ bool isBlocked(const scene_t &scene, Ray3D &shadowRay,
        const Hittable *&obj, const LightSource *light)
    {
        for (Hittable *&otherObj: scene.objs) {
            if (otherObj->getColor() == obj->getColor()
                && otherObj->getOrigin() == obj->getOrigin()) {
                continue;
            }
            Point blockPoint;
            if (otherObj->hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light->getOrigin()).length() < shadowRay.direction.length())
                return true;
        }
        return false;
    }

    __device__ void setColorBrightness(Color &color, const Point &hPoint,
        const scene_t &scene, const Hittable *obj, double ambiantLight)
    {
        float pixelBrightness = ambiantLight;
        double incidence = 0;

        for (LightSource *&light: scene.lights) {
            Vector shadowVec = hPoint - light->getOrigin();
            Ray3D shadowRay(light->getOrigin(), shadowVec);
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

    __global__ void print(const scene_t &scene, std::vector<Color> &pixels)
    {
        double height = scene.cam.screen.height.y;
        double width = scene.cam.screen.width.x;
        double x(threadIdx.x);
        double y(blockIdx.x);
        size_t index(0);
        bool hasHit(false);
        Point firstHPoint;

        Ray3D camRay = scene.cam.ray(x, y, width, height);
        // calcul de la couleur du pixel
        double vecLenght = 0;
        Color color;
        for (size_t i = 0; i < scene.objs.size(); ++i) {
            Point hPoint;
            if (scene.objs[i]->hits(camRay, hPoint, 2)) {
                if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                    color = scene.objs[i]->getColor();
                    index = i;
                    hasHit = true;
                    firstHPoint = hPoint;
                    vecLenght = Vector(hPoint - scene.cam.origin).length();
                }
            }
        }
        if (hasHit)
            setColorBrightness(color, firstHPoint, scene, scene.objs[index], 0.30);
        pixels.at(y * height + x) = color;
    }


    void checkConf(RayConfig &rconf, Camera &cam,
        std::vector<std::unique_ptr<Hittable>> &objs,
        std::vector<std::unique_ptr<LightSource>> &lights)
    {
        try { rconf.readSpheres(objs); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No spheres" << e.what() << std::endl; }
        try { rconf.readPlans(objs); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Plans " << e.what() << std::endl; }
        try { rconf.readLights(lights); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Lights " << e.what() << std::endl; }
        try { cam = rconf.readCamera(); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Cam " << e.what() << std::endl; }
    }
}

bool checkArgs(int argc, char *const *argv) {
    if (argc < 2 || access(argv[1], F_OK) == -1 ||
        std::string(argv[1]) == "-help") {
        std::cout << "USAGE: ./raytracer <SCENE_FILE>" << std::endl
        << "  SCENE_FILE: scene configuration" << std::endl;
        return false;
    }
    return true;
}

int main(int argc, char *const *argv)
{
    if (!checkArgs(argc, argv))
        return 84;

    RayConfig rconf(argv[1]);
    std::vector<std::unique_ptr<rt::Hittable>> objs;
    std::vector<std::unique_ptr<rt::LightSource>> lights;
    rt::Screen3D rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    rt::Point origin(0, 0, 0);
    rt::Camera cam(origin, rec);
    rt::checkConf(rconf, cam, objs, lights);
    std::cout << "P3" << std::endl;
    std::cout << cam.screen.width.x << " " << cam.screen.height.y << std::endl;
    std::cout << "255" << std::endl;
    /*---------------ARRAY PIXELS---------------*/
    std::vector<rt::Color> pixels;
    std::vector<rt::Color> *cudaPixels(nullptr);

    pixels.resize(cam.screen.width.x * cam.screen.width.y);

    cudaMalloc(&cudaPixels, sizeof(pixels));
    /*---------------ARRAY PIXELS---------------*/
    /*---------------SCENE COPY---------------*/
    std::vector<rt::Hittable *> *cudaObjs(nullptr);
    std::vector<rt::LightSource *> *cudaLights(nullptr);

    cudaMalloc(&cudaObjs, sizeof(objs));
    cudaMalloc(&cudaLights, sizeof(lights));

    for (auto &obj: objs) {
        rt::Hittable *cudaHittable(nullptr);

        cudaMalloc(&cudaHittable, sizeof(*obj));
        cudaMemcpy(cudaHittable, obj.get(), sizeof(*obj), cudaMemcpyHostToDevice);

        cudaObjs->emplace_back(cudaHittable);
    }
    for (auto &light: lights) {
        rt::LightSource *cudaLight(nullptr);

        cudaMalloc(&cudaLight, sizeof(*light));
        cudaMemcpy(cudaLight, light.get(), sizeof(*light), cudaMemcpyHostToDevice);

        cudaLights->emplace_back(cudaLight);
    }

    rt::Camera *cudaCam(nullptr);

    cudaMalloc(&cudaCam, sizeof(cam));
    cudaMemcpy(cudaCam, &cam, sizeof(cam), cudaMemcpyHostToDevice);

    rt::scene_t scene(*cudaObjs, *cudaLights, *cudaCam);
    rt::scene_t *cudaScene(nullptr);

    cudaMalloc(&cudaScene, sizeof(scene));
    cudaMemcpy(cudaScene, &scene, sizeof(scene), cudaMemcpyHostToDevice);
    /*---------------SCENE COPY---------------*/
    rt::print<<<cam.screen.width.y, cam.screen.width.x>>>(*cudaScene, *cudaPixels);
    cudaMemcpy(&pixels, cudaPixels, sizeof(pixels), cudaMemcpyDeviceToHost);

    for (size_t i = 0; i < (cam.screen.width.x * cam.screen.height.y); i++)
        std::cout << pixels.at(i) << std::endl;

    return 0;
}
