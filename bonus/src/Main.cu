/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <iostream>
#include <thread>

#include "RayConfig.cuh"
#include "PixelCompute.cuh"
#include "SFMLModule.cuh"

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

rt::Camera checkShapes(RayConfig &rconf,
    std::vector<std::unique_ptr<rt::Sphere>> &spheres,
    std::vector<std::unique_ptr<rt::Plane>> &planes,
    std::vector<std::unique_ptr<rt::LightSource>> &lights)
{
    rt::Camera cam;

    try { rconf.readSpheres(spheres); }
    catch (libconfig::SettingNotFoundException &e) { std::cerr << "No spheres" << e.what() << std::endl; }
    try { rconf.readPlans(planes); }
    catch (libconfig::SettingNotFoundException &e) { std::cerr << "No planes" << e.what() << std::endl; }
    try { rconf.readLights(lights); }
    catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Lights " << e.what() << std::endl; }
    try { cam = rconf.readCamera(); }
    catch (libconfig::SettingNotFoundException &e) { std::cerr << "No Cam " << e.what() << std::endl; }

    return cam;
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

rt::scene *cudAllocScene(
    std::vector<std::unique_ptr<rt::Sphere>> &spheres,
    std::vector<std::unique_ptr<rt::Plane>> &planes,
    std::vector<std::unique_ptr<rt::Triangle>> &triangles,
    std::vector<std::unique_ptr<rt::Cylinder>> &cylinders,
    std::vector<std::unique_ptr<rt::Cone>> &cones,
    std::vector<std::unique_ptr<rt::LightSource>> &lights,
    rt::Camera &cudaCam, size_t &cudaStart
){
    rt::Sphere *cudaSpheres(CudAlloc(spheres));
    rt::Plane *cudaPlanes(CudAlloc(planes));
    rt::Triangle *cudaTriangles(CudAlloc(triangles));
    rt::Cylinder *cudaCylinders(CudAlloc(cylinders));
    rt::Cone *cudaCones(CudAlloc(cones));
    rt::LightSource *cudaLights(CudAlloc(lights));
    rt::scene *cudaScene(nullptr);
    rt::scene scene(
        cudaSpheres, cudaPlanes, cudaTriangles,
        cudaCylinders, cudaCones, cudaLights,
        cudaCam, cudaStart,
        spheres.size(), planes.size(), triangles.size(),
        cylinders.size(), cones.size(), lights.size()
    );
    cudaMalloc(&cudaScene, sizeof(rt::scene));
    cudaMemcpy(cudaScene, &scene, sizeof(rt::scene), cudaMemcpyHostToDevice);
    return cudaScene;
}

void splitlines(const rt::Camera &cam, const rt::scene &cudaScene, rt::Camera &cudaCam,
    size_t &cudaStart, uint8_t &cudaPixels, u_int8_t &pixels, size_t start = 0)
{
    size_t newHeight(std::min(READ_SIZE / cam.screen.width.length(), cam.screen.height.length() - start));
    size_t height(std::min(newHeight, size_t(512)));
    size_t size(height * cam.screen.width.length());

    cudaMemcpy(&cudaCam, &cam, sizeof(rt::Camera), cudaMemcpyHostToDevice);
    cudaMemcpy(&cudaStart, &start, sizeof(size_t), cudaMemcpyHostToDevice);
    rt::PixelCompute<<<cam.screen.width.length(), height>>>(cudaScene, &cudaPixels, cudaStart);
    cudaMemcpy(&pixels + sizeof(uint32_t) * size_t(start * cam.screen.width.length()),
        &cudaPixels, sizeof(uint32_t) * size, cudaMemcpyDeviceToHost);

    if (height < size_t(cam.screen.height.length() - start))
        splitlines(cam, cudaScene, cudaCam, cudaStart, cudaPixels, pixels, start + height);
}

template <typename ...Args>
void displayThread(bool &end, rt::Camera &cam, uint8_t *pixels, Args... args)
{
    SFMLModule window(args...);

    while (window.isOpen()) {
        window.display(pixels);
        window.pollEvents(cam);
    }
    end = true;
}

int main(int argc, char *const *argv)
{
    if (!checkArgs(argc, argv))
        return 84;
    RayConfig rconf(argv[1]);
    std::vector<std::unique_ptr<rt::Sphere>> spheres;
    std::vector<std::unique_ptr<rt::Plane>> planes;
    std::vector<std::unique_ptr<rt::Triangle>> triangles;
    std::vector<std::unique_ptr<rt::Cylinder>> cylinders;
    std::vector<std::unique_ptr<rt::Cone>> cones;
    std::vector<std::unique_ptr<rt::LightSource>> lights;
    size_t *cudaStart(nullptr);
    uint8_t *cudaPixels(nullptr);
    rt::Camera *cudaCam(nullptr);
    rt::Camera cam(checkShapes(rconf, spheres, planes, lights));
    bool end(false);

    cudaMalloc(&cudaCam, sizeof(rt::Camera));
    cudaMalloc(&cudaStart, sizeof(size_t));
    cudaMalloc(&cudaPixels, sizeof(uint32_t) * READ_SIZE);

    rt::scene *cudaScene(cudAllocScene(spheres, planes, triangles, cylinders, cones, lights, *cudaCam, *cudaStart));
    uint8_t *pixels((u_int8_t *)calloc(cam.screen.width.length() * cam.screen.height.length(), sizeof(u_int32_t)));
    uint8_t *pixelArray((u_int8_t *)calloc(cam.screen.width.length() * cam.screen.height.length(), sizeof(u_int32_t)));
    std::jthread display(
        displayThread<const std::string &, size_t, size_t>,
        std::ref(end), std::ref(cam), pixelArray,
        "RayTracer", cam.screen.width.length(), cam.screen.height.length()
    );
    while (not end) {
        splitlines(cam, *cudaScene, *cudaCam, *cudaStart, *cudaPixels, *pixels);
        memcpy(pixelArray, pixels, cam.screen.width.length() * cam.screen.height.length() * sizeof(uint32_t));
    }

    free(pixels);
    free(pixelArray);
    return 0;
}
