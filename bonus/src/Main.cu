/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <algorithm>
#include <iostream>
#include <vector>
#include <memory>

#include "RayConfig.cuh"
#include "PixelCompute.cuh"

#define READ_SIZE 500 * 500


bool checkArgs(int argc, char *const *argv) {
    if (argc < 2 || access(argv[1], F_OK) == -1 ||
        std::string(argv[1]) == "-help") {
        std::cout << "USAGE: ./raytracer <SCENE_FILE>" << std::endl
        << "  SCENE_FILE: scene configuration" << std::endl;
        return false;
    }
    return true;
}

void checkShapes(RayConfig &rconf, rt::Camera &cam,
    std::vector<std::unique_ptr<rt::Sphere3D>> &objs,
    std::vector<std::unique_ptr<rt::LightSource>> &lights)
{
    try { rconf.readSpheres(objs); }
    catch (libconfig::SettingNotFoundException &e) { std::cerr << "No spheres" << e.what() << std::endl; }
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

rt::Scene *cudAllocScene(rt::Camera &cam,
    std::vector<std::unique_ptr<rt::Sphere3D>> &objs,
    std::vector<std::unique_ptr<rt::LightSource>> &lights)
{
    rt::Sphere3D *cudaObjs(CudAlloc(objs));
    rt::LightSource *cudaLights(CudAlloc(lights));
    rt::Camera *cudaCam(nullptr);

    cudaMalloc(&cudaCam, sizeof(cam));
    cudaMemcpy(cudaCam, &cam, sizeof(cam), cudaMemcpyHostToDevice);

    rt::Scene scene(cudaObjs, cudaLights, *cudaCam, objs.size(), lights.size());
    rt::Scene *cudaScene(nullptr);

    cudaMalloc(&cudaScene, sizeof(scene));
    cudaMemcpy(cudaScene, &scene, sizeof(scene), cudaMemcpyHostToDevice);

    return cudaScene;
}

void splitlines(const rt::Camera &cam, const rt::Scene &cudaScene, size_t *cudaStart,
    rt::Color *cudaPixels, rt::Color *pixels, size_t start = 0)
{
    size_t newHeight(std::min(READ_SIZE / cam.screen.width.x, cam.screen.height.y - start));
    size_t height(std::min(newHeight, size_t(500)));
    size_t size(height * cam.screen.width.x);

    cudaMemcpy(cudaStart, &start, sizeof(start), cudaMemcpyHostToDevice);
    rt::PixelCompute<<<cam.screen.width.x, height>>>(cudaScene, cudaPixels, *cudaStart);
    cudaMemcpy(pixels, cudaPixels, sizeof(rt::Color) * size, cudaMemcpyDeviceToHost);

    for (size_t i(0); i < size; i += 1)
        std::cout << pixels[i] << std::endl;
    if (height < size_t(cam.screen.height.y - start))
        splitlines(cam, cudaScene, cudaStart, cudaPixels, pixels, start + height);
}


int main(int argc, char *const *argv)
{
    if (!checkArgs(argc, argv))
        return 84;
    RayConfig rconf(argv[1]);
    std::vector<std::unique_ptr<rt::Sphere3D>> objs;
    std::vector<std::unique_ptr<rt::LightSource>> lights;
    rt::Screen3D rec({-100, -50, 50}, {200, 0, 0}, {0, 100, 0});
    rt::Point origin(0, 0, 0);
    rt::Camera cam(origin, rec);

    checkShapes(rconf, cam, objs, lights);
    size_t pix(std::min<double>(cam.screen.width.x * cam.screen.height.y, READ_SIZE));

    rt::Scene *cudaScene(cudAllocScene(cam, objs, lights));
    rt::Color pixels[READ_SIZE];
    rt::Color *cudaPixels(nullptr);
    size_t *cudaStart(nullptr);

    cudaMalloc(&cudaStart, sizeof(size_t));
    cudaMalloc(&cudaPixels, sizeof(rt::Color) * READ_SIZE);

    std::cout << "P3" << std::endl;
    std::cout << cam.screen.width.x << " " << cam.screen.height.y << std::endl;
    std::cout << "255" << std::endl;
    splitlines(cam, *cudaScene, cudaStart, cudaPixels, pixels);
    return 0;
}
