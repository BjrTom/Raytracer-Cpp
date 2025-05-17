/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <iostream>
#include <thread>

#include "RayConfig.cuh"
#include "Scene.cuh"
#include "SFMLModule.cuh"

#define READ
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

rt::Scene &cudAllocScene(RayConfig &rconf, rt::Camera &cudaCam, size_t &cudaStart
) {
    std::vector<std::unique_ptr<rt::Sphere>> spheres;
    std::vector<std::unique_ptr<rt::Plane>> planes;
    std::vector<std::unique_ptr<rt::Triangle>> triangles;
    std::vector<std::unique_ptr<rt::Cylinder>> cylinders;
    std::vector<std::unique_ptr<rt::Cone>> cones;
    std::vector<std::unique_ptr<rt::PointLight>> pointLights;

    rt::Sphere *cudaSpheres(CudAlloc(rconf.readPrimitives
        (spheres, "spheres", &PrimitiveFactory::createSphere)));
    rt::Plane *cudaPlanes(CudAlloc(rconf.readPrimitives
        (planes, "planes", &PrimitiveFactory::createPlane)));
    rt::Triangle *cudaTriangles(CudAlloc(rconf.readPrimitives
        (triangles, "triangles", &PrimitiveFactory::createTriangle)));
    rt::Cylinder *cudaCylinders(CudAlloc(cylinders));
    rt::Cone *cudaCones(CudAlloc(cones));
    rt::PointLight *cudaPointLights(CudAlloc(rconf.readLights
        (pointLights, "point", &LightFactory::createPointLight)));

    rt::Scene *cudaScene(nullptr);
    rt::Scene scene(
        cudaSpheres, cudaPlanes, cudaTriangles,
        cudaCylinders, cudaCones, cudaPointLights,
        cudaCam, cudaStart,
        spheres.size(), planes.size(), triangles.size(),
        cylinders.size(), cones.size(), pointLights.size()
    );
    cudaMalloc(&cudaScene, sizeof(rt::Scene));
    cudaMemcpy(cudaScene, &scene, sizeof(rt::Scene), cudaMemcpyHostToDevice);
    return *cudaScene;
}

void splitlines(const rt::Camera &cam, const rt::Scene &cudaScene, rt::Camera &cudaCam,
    size_t &cudaStart, uint8_t *cudaPixels, u_int8_t *pixels, size_t start = 0)
{
    size_t newHeight(std::min(READ_SIZE / cam.screen.width.length(), cam.screen.height.length() - start));
    size_t height(std::min(newHeight, size_t(512)));
    size_t size(height * cam.screen.width.length());

    cudaMemcpy(&cudaCam, &cam, sizeof(rt::Camera), cudaMemcpyHostToDevice);
    cudaMemcpy(&cudaStart, &start, sizeof(size_t), cudaMemcpyHostToDevice);
    rt::PixelCompute<<<cam.screen.width.length(), height>>>(cudaScene, cudaPixels, cudaStart);
    cudaMemcpy(pixels + sizeof(uint32_t) * size_t(start * cam.screen.width.length()),
        cudaPixels, sizeof(uint32_t) * size, cudaMemcpyDeviceToHost);

    if (height < size_t(cam.screen.height.length() - start))
        splitlines(cam, cudaScene, cudaCam, cudaStart, cudaPixels, pixels, start + height);
}

template <typename ...Args>
void displayThread(bool &end, rt::Camera &cam, const uint8_t *pixels, Args... args)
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
    rt::Camera cam(rconf.readCamera());
    rt::Camera *cudaCam(nullptr);
    uint8_t *cudaPixels(nullptr);
    size_t *cudaStart(nullptr);
    bool end(false);

    cudaMalloc(&cudaCam, sizeof(rt::Camera));
    cudaMalloc(&cudaStart, sizeof(size_t));
    cudaMalloc(&cudaPixels, sizeof(uint32_t) * READ_SIZE);

    rt::Scene *cudaScene(&cudAllocScene(rconf, *cudaCam, *cudaStart));
    uint8_t *pixels((u_int8_t *)calloc(cam.screen.width.length() * cam.screen.height.length(), sizeof(u_int32_t)));
    uint8_t *pixelArray((u_int8_t *)calloc(cam.screen.width.length() * cam.screen.height.length(), sizeof(u_int32_t)));
    std::jthread display(
        displayThread<const std::string &, size_t, size_t>,
        std::ref(end), std::ref(cam), pixelArray,
        "RayTracer", cam.screen.width.length(), cam.screen.height.length()
    );
    while (not end) {
        splitlines(cam, *cudaScene, *cudaCam, *cudaStart, cudaPixels, pixels);
        memcpy(pixelArray, pixels, cam.screen.width.length() * cam.screen.height.length() * sizeof(uint32_t));
    }

    free(pixels);
    free(pixelArray);
    return 0;
}
