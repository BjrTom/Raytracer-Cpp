/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include "cuda_runtime.h"
#include "device_launch_parameters.h"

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
        Sphere3D *spheres;
        Plane *planes;
        LightSource *lights;
        Camera *cam;
        size_t sphereSize;
        size_t planeSize;
        size_t lightSize;
    } scene_t;

    __device__ bool isBlocked(
        size_t sphereSize,
        Sphere3D *spheres,
        Sphere3D &obj,
        LightSource &light,
        Ray3D &shadowRay
    ){
        for (size_t i = 0; i < sphereSize; i++) { // FIX
            if (spheres[i].getColor() == obj.getColor()
                && spheres[i].getOrigin() == obj.getOrigin()) {
                continue;
            }
            Point blockPoint;
            if (spheres[i].hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light.getOrigin()).length() < shadowRay.direction.length())
                return true;
        }
        return false;
    }

    __device__ void setColorBrightness(
        size_t sphereSize,
        size_t lightSize,
        Sphere3D *spheres,
        Sphere3D &obj,
        LightSource *lights,
        Point &hPoint,
        Color &color)
        // , Point &hPoint,
        // scene_t &scene, Hittable &obj, double ambiantLight)
    {
        double pixelBrightness = 0.3;
        double incidence = 0;

        for (size_t i = 0; i < lightSize; i++) { // FIX
            Vector shadowVec = hPoint - lights[i].getOrigin();
            Ray3D shadowRay(lights[i].getOrigin(), shadowVec);
            Point lightHPoint;
            if (not obj.hits(shadowRay, lightHPoint, 2))
                return;
            if (std::abs(hPoint.x - lightHPoint.x) < ERROR_MARGIN
                && std::abs(hPoint.y - lightHPoint.y) < ERROR_MARGIN
                && std::abs(hPoint.z - lightHPoint.z) < ERROR_MARGIN) {
                if (not isBlocked(sphereSize, spheres, obj, lights[i], shadowRay)) {
                    incidence = obj.getNormal(hPoint).getIncidence(shadowVec) - 90;
                    pixelBrightness = lights[i].brightness * (incidence / 90) > pixelBrightness
                        ? lights[i].brightness * (incidence / 90) : pixelBrightness;
                }
            }
        }
        color *= pixelBrightness;
    }

    __global__ void print(
        size_t sphereSize,
        size_t planeSize,
        size_t lightSize,
        Sphere3D *spheres,
        Plane *planes,
        LightSource *lights,
        Camera *cam,
        Color *pixels
    ){
        double height(cam->screen.height.y);
        double width(cam->screen.width.x);
        double x(threadIdx.x);
        double y(blockIdx.x);

        Point firstHPoint;
        size_t index(0);
        bool hasHit(false);

        Ray3D camRay(cam->ray(x, y, width, height));
        // calcul de la couleur du pixel
        double vecLenght(0);
        Color color;
        for (size_t i = 0; i < sphereSize; i += 1) {
            Point hPoint;
            if (spheres[i].hits(camRay, hPoint, 2)) {
                if (vecLenght == 0 || Vector(hPoint - cam->origin).length() < vecLenght) {
                    color = spheres[i].getColor();
                    index = i;
                    hasHit = true;
                    firstHPoint = hPoint;
                    vecLenght = Vector(hPoint - cam->origin).length();
                }
            }
        }
        if (hasHit)
            setColorBrightness(sphereSize, lightSize, spheres, spheres[index], lights, firstHPoint, color);
        pixels[int(y * width + x)] = color;
    }

    void checkConf(RayConfig &rconf, Camera &cam,
        std::vector<std::unique_ptr<Sphere3D>> &spheres,
        std::vector<std::unique_ptr<Plane>> &planes,
        std::vector<std::unique_ptr<LightSource>> &lights)
    {
        try { rconf.readSpheres(spheres); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No spheres" << e.what() << std::endl; }
        try { rconf.readPlans(planes); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Plans " << e.what() << std::endl; }
        try { rconf.readLights(lights); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Lights " << e.what() << std::endl; }
        try { cam = rconf.readCamera(); }
        catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Cam " << e.what() << std::endl; }
    }

    template<typename T>
    T *CudAlloc(std::vector<std::unique_ptr<T>> &vec)
    {
        T *cudaVec(nullptr);
        T tempVec[vec.size()];

        for (size_t i(0); i < vec.size(); i += 1)
            tempVec[i] = *vec.at(i);

        cudaMalloc(&cudaVec, sizeof(tempVec));
        cudaMemcpy(cudaVec, tempVec, sizeof(tempVec), cudaMemcpyHostToDevice);

        return cudaVec;
    }

    // template<typename T>
    // void freeCuda(T *toFree, size_t size)
    // {
    //     T *temp[size](nullptr);

    //     cudaMemcpy(temp, toFree, sizeof(temp), cudaMemcpyDeviceToHost);
    //     for (size_t i(0); i < size; i += 1)
    //         cudaFree(temp[i]);
    //     cudaFree(toFree);
    // }
}

bool checkArgs(int argc, char *const *argv)
{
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
    std::vector<std::unique_ptr<rt::Sphere3D>> spheres;
    std::vector<std::unique_ptr<rt::Plane>> planes;
    std::vector<std::unique_ptr<rt::LightSource>> lights;
    rt::Screen3D rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    rt::Point origin(0, 0, 0);
    rt::Camera cam(origin, rec);
    rt::checkConf(rconf, cam, spheres, planes, lights);

    std::cout << "P3" << std::endl;
    std::cout << cam.screen.width.x << " " << cam.screen.height.y << std::endl;
    std::cout << "255" << std::endl;
    /*---------------SCENE COPY---------------*/
    rt::Sphere3D *cudaSpheres(rt::CudAlloc(spheres));
    rt::Plane *cudaPlanes(rt::CudAlloc(planes));
    rt::LightSource *cudaLights(rt::CudAlloc(lights));

    rt::Camera *cudaCam(nullptr);

    cudaMalloc(&cudaCam, sizeof(cam));
    cudaMemcpy(cudaCam, &cam, sizeof(cam), cudaMemcpyHostToDevice);

    // rt::scene_t scene(
    //     cudaSpheres, cudaPlanes, cudaLights, cudaCam,
    //     spheres.size(), planes.size(), lights.size()
    // );
    // rt::scene_t *cudaScene(nullptr);

    // cudaMalloc(&cudaScene, sizeof(scene));
    // cudaMemcpy(cudaScene, &scene, sizeof(scene), cudaMemcpyHostToDevice);
    /*---------------SCENE COPY---------------*/
    /*---------------ARRAY PIXELS---------------*/
    rt::Color pixels[int(cam.screen.width.x * cam.screen.height.y)];
    rt::Color *cudaPixels(nullptr);

    cudaMalloc(&cudaPixels, sizeof(pixels));
    /*---------------ARRAY PIXELS---------------*/
    rt::print<<<cam.screen.height.y, cam.screen.width.x>>>(
        spheres.size(), planes.size(), lights.size(),
        cudaSpheres, cudaPlanes, cudaLights,
        cudaCam, cudaPixels
    );
    cudaMemcpy(pixels, cudaPixels, sizeof(pixels), cudaMemcpyDeviceToHost);

    // cudaFree(cudaSpheres);
    // cudaFree(cudaPlanes);
    // cudaFree(cudaLights);
    // cudaFree(cudaCam);
    // cudaFree(cudaScene);
    // cudaFree(cudaPixels);

    for (size_t i = 0; i < (cam.screen.width.x * cam.screen.height.y); i++)
        std::cout << pixels[i] << std::endl;
    return 0;
}
