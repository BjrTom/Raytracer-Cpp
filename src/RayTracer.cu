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

__global__ void vectorAdd(rt::Color *array, rt::Sphere3D *s, rt::Camera *cam, rt::LightSource *light, int ratioX, int ratioY)
{
    double x = threadIdx.x / ratioX;
    double y = blockIdx.x / ratioY;

    rt::Point hpoint = s->hits(ray(*cam, x, y), 1);
    rt::Color color = hpoint.isZero() ? rt::Color(0, 0, 0) : s->color;
    if (not hpoint.isZero()) {
        rt::Vector shadowVec(light->origin - hpoint);
        rt::Ray3D shadowRay(hpoint, shadowVec);
        rt::Point lightHPoint = s->hits(shadowRay, 1);
        if (std::round(hpoint.x) == std::round(lightHPoint.x) && std::round(hpoint.y) == std::round(lightHPoint.y) && std::round(hpoint.z) == std::round(lightHPoint.z))
            color *= light->brightness;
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

    rt::Color *array = nullptr;
    rt::Color *toto = (rt::Color *)malloc(sizeof(rt::Color) * 2000 * 2000);

    cudaMalloc(&array, sizeof(rt::Color) * 2000 * 2000);

    vectorAdd<<<2000, 2000>>>(array, &s, &cam, &light, 2000, 2000);

    cudaMemcpy(array, toto, sizeof(rt::Color) * 2000 * 2000, cudaMemcpyDeviceToHost);

    std::cout << "P3" << std::endl << "2000 2000" << std::endl << "255" << std::endl;

    for (size_t i = 0; i < 2000 * 2000; i += 1)
        std::cout << toto[i][0] << " " << toto[i][1] << " " << toto[i][2] << std::endl;

    cudaFree(array);
    return 0;
}
