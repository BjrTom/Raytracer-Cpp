#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#include <cstdio>
#include <iostream>
#include <cmath>

#include "Camera.cuh"
#include "Point.cuh"
#include "Vector.cuh"
#include "Ray.cuh"
#include "Sphere3D.cuh"
#include "Rectangle3D.cuh"
#include "Light.cuh"

#include <iostream>
#include <stdlib.h>


namespace rt
{
    typedef struct raytracer_s {
        Sphere3D sphere;
        Camera cam;
        LightSource light;
    } raytracer_t;
}

__global__ void vectorAdd(rt::Color *array, rt::raytracer_t *data, int ratioX, int ratioY)
{
    double x = threadIdx.x / ratioX;
    double y = blockIdx.x / ratioY;

    rt::Point hpoint(data->sphere.hits(data->cam.ray(x, y), 1));
    rt::Color color(hpoint.isZero() ? rt::Color(0, 0, 0) : data->sphere.color);
    if (not hpoint.isZero()) {
        rt::Vector shadowVec(data->light.origin - hpoint);
        rt::Ray shadowRay(hpoint, shadowVec);
        rt::Point lightHPoint = data->sphere.hits(shadowRay, 1);
        if (std::round(hpoint.x) == std::round(lightHPoint.x)
            && std::round(hpoint.y) == std::round(lightHPoint.y)
            && std::round(hpoint.z) == std::round(lightHPoint.z))
            color *= data->light.brightness;
        else
            color *= 0.3;
    }
    array[blockIdx.x * 2000 + threadIdx.x] = color;
}

int main()
{
    rt::Sphere3D s({0, 0, -100}, 20, rt::Color(255, 0, 0));
    rt::Screen3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    rt::Point origin;
    rt::Camera cam(origin, rec);
    rt::LightSource light({0, 50, 50}, rt::Color(255, 255, 255), 1);

    rt::raytracer_t ray(s, cam, light);
    rt::Color *array = (rt::Color *)malloc(sizeof(rt::Color) * 2000 * 2000);

    rt::raytracer_t *rayCuda(nullptr);
    rt::Color *arrayCuda(nullptr);

    cudaMalloc(&rayCuda, sizeof(rt::raytracer_t));
    cudaMalloc(&arrayCuda, sizeof(rt::Color) * 2000 * 2000);

    cudaMemcpy(rayCuda, &ray, sizeof(rt::raytracer_t), cudaMemcpyHostToDevice);
    vectorAdd<<<2000, 2000>>>(arrayCuda, rayCuda, 2000, 2000);
    cudaMemcpy(array, arrayCuda, sizeof(rt::Color) * 2000 * 2000, cudaMemcpyDeviceToHost);

    std::cout << "P3" << std::endl << "2000 2000" << std::endl << "255" << std::endl;
    for (size_t i = 0; i < 2000 * 2000; i += 1)
        std::cout << array[i][0] << " " << array[i][1] << " " << array[i][2] << std::endl;

    cudaFree(arrayCuda);
    cudaFree(rayCuda);
    return 0;
}
