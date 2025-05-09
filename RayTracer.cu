#include "cuda_runtime.h"
#include "device_launch_parameters.h"

#include <cstdio>
#include <iostream>
#include <cmath>

#include "Camera.hpp"
#include "Point.hpp"
#include "Vector.hpp"
#include "Ray3D.hpp"
#include "Sphere3D.hpp"
#include "Rectangle3D.hpp"
#include "Light.hpp"

#include <iostream>
#include <stdlib.h>

__global__ void vectorAdd(rt::Color *array)
{
    double x = threadIdx.x / 2000;
    double y = blockIdx.x / 2000;

    rt::Sphere3D s({0, 0, -100}, 20, rt::Color(255, 0, 0));
    rt::Screen3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    rt::Point origin;
    rt::Camera cam(origin, rec);
    rt::LightSource light({0, 50, 50}, rt::Color(255, 255, 255), 1);
    float ambiant_light = 0.3;


    // for (double y = 0; y < 1; y += 0.0005) {
    //     for (double x = 0; x < 1; x += 0.0005) {
    rt::Point hpoint = rt::hits(s, cam.ray(x, y), 1);
    rt::Color color = hpoint.isZero() ? rt::Color(0, 0, 0) : s.color;
    if (not hpoint.isZero()) {
        rt::Vector shadowVec = light.origin - hpoint;
        rt::Ray3D shadowRay(hpoint, shadowVec);
        rt::Point lightHPoint = rt::hits(s, shadowRay, 1);
        if (std::round(hpoint.x) == std::round(lightHPoint.x) && std::round(hpoint.y) == std::round(lightHPoint.y) && std::round(hpoint.z) == std::round(lightHPoint.z))
            color *= light.brightness;
        else
            color *= ambiant_light;
    }
    array[blockIdx.x * 2000 + threadIdx.x] = color;
    // std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
    //     }
    // }
}

int main()
{
    // int a[] = { 1,2,3 };
    // int b[] = { 4,5,6 };
    // int c[sizeof(a) / sizeof(int)] = { 0 };

    // int *cudaA = nullptr;
    // int *cudaB = nullptr;
    // int *cudaC = nullptr;

    rt::Color *array = nullptr;
    rt::Color *toto = (rt::Color *)malloc(sizeof(rt::Color) * 2000 * 2000);

    cudaMalloc(&array, sizeof(rt::Color) * 2000 * 2000);

    // cudaMalloc(&cudaB, sizeof(b));
    // cudaMalloc(&cudaC, sizeof(c));

    // cudaMemcpy(cudaA, a, sizeof(a), cudaMemcpyHostToDevice);
    // cudaMemcpy(cudaB, b, sizeof(b), cudaMemcpyHostToDevice);

    vectorAdd<<<2000, 2000>>>(array);

    cudaMemcpy(array, toto, sizeof(rt::Color) * 2000 * 2000, cudaMemcpyDeviceToHost);

    // for (int i = 0; i < sizeof(c) / sizeof(int); i++)
    //     std::cout << c[i] << std::endl;

    std::cout << "P3" << std::endl << "2000 2000" << std::endl << "255" << std::endl;

    for (size_t i = 0; i < 2000 * 2000; i += 1)
        std::cout << toto[i][0] << " " << toto[i][1] << " " << toto[i][2] << std::endl;

    // Sphere3D s({0, 0, -100}, 20, Color(255, 0, 0));
    // Screen3D rec({-20, -20, 50}, {40, 0, 0}, {0, 40, 0});
    // Point origin;
    // Camera cam(origin, rec);
    // LightSource light({0, 50, 50}, Color(255, 255, 255), 1);
    // float ambiant_light = 0.3;

    // std::cout << "P3" << std::endl << "2000 2000" << std::endl << "255" << std::endl;
    // for (double y = 0; y < 1; y += 0.0005) {
    //     for (double x = 0; x < 1; x += 0.0005) {
    //         Point hpoint = s.hits(cam.ray(x, y), 1);
    //         Color color = hpoint.isZero() ? Color(0, 0, 0) : s.color;
    //         if (not hpoint.isZero()) {
    //             Vector shadowVec = light.origin - hpoint;
    //             Ray3D shadowRay(hpoint, shadowVec);
    //             Point lightHPoint = s.hits(shadowRay, 1);
    //             if (std::round(hpoint.x) == std::round(lightHPoint.x) && std::round(hpoint.y) == std::round(lightHPoint.y) && std::round(hpoint.z) == std::round(lightHPoint.z))
    //                 color *= light.brightness;
    //             else
    //                 color *= ambiant_light;
    //         }
    //         std::cout << color[0] << " " << color[1] << " " << color[2] << std::endl;
    //     }
    // }
    return 0;
}
