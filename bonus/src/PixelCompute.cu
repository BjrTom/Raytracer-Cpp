/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cmath>
#include "Scene.cuh"
// #include "stdio.h"
namespace rt
{
    template<typename T>
    __device__ void setColorBrightness(const Scene &scene, const T &obj,
        Color &color, const Point &hPoint)
    {
        Color lightColor;

        // printf("point size: %ld, directional size: %ld\n", scene.pointSize, scene.directionalSize);
        for (size_t i = 0;; i += 1) {
            // printf("i: %ld\n", i);
            if (i < scene.pointSize)
                lightColor += scene.points[i].getLightColor(scene, hPoint, obj);
            else if (i - scene.pointSize < scene.directionalSize)
                lightColor += scene.directionals[i - scene.pointSize].getLightColor(scene, hPoint, obj);
            else break;
        }
        // printf("out\n");
        lightColor += scene.ambient.color * scene.ambient.brightness;
        lightColor.clamp();
        color *= lightColor;
    }

    template<typename T>
    __device__ void checkHit(const Scene &scene, const T &obj, Color &color, const Ray &camRay,
        Point &firstHPoint, double &vecLenght, ssize_t &index, size_t i)
    {
        Point hPoint;

        if (obj.hits(camRay, hPoint, 2)
            and IS_CLOSE(camRay.direction.normalize(), Vector(hPoint - scene.cam.origin).normalize())) {
            if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                color = obj.color;
                index = i;
                firstHPoint = hPoint;
                vecLenght = Vector(hPoint - scene.cam.origin).length();
            }
        }
    }

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start)
    {
        double x = blockIdx.x;
        double y = threadIdx.x;
        double vecLenght = 0;
        ssize_t index = -1;
        Color color;
        Point firstHPoint;
        Ray camRay = scene.cam.ray(x, y + start);
        size_t pos = (y * scene.cam.screen.width.length() + x) * 4;

        for (size_t i = 0;; i += 1) {
            if (SPHERE(i) < scene.sphereSize)
                checkHit(scene, scene.spheres[SPHERE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else if (PLANE(i) < scene.planeSize)
                checkHit(scene, scene.planes[PLANE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else if (TRIANGLE(i) < scene.triangleSize)
                checkHit(scene, scene.triangles[TRIANGLE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else if (RECTANGLE(i) < scene.rectangleSize)
                checkHit(scene, scene.rectangles[RECTANGLE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else if (CYLINDER(i) < scene.cylinderSize)
                checkHit(scene, scene.cylinders[CYLINDER(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else if (CONE(i) < scene.coneSize)
                checkHit(scene, scene.cones[CONE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else break;
        }
        if (index != -1) {
            if (SPHERE(index) < scene.sphereSize)
                setColorBrightness(scene, scene.spheres[SPHERE(index)], color, firstHPoint);
            else if (PLANE(index) < scene.planeSize)
                setColorBrightness(scene, scene.planes[PLANE(index)], color, firstHPoint);
            else if (TRIANGLE(index) < scene.triangleSize)
                setColorBrightness(scene, scene.triangles[TRIANGLE(index)], color, firstHPoint);
            else if (RECTANGLE(index) < scene.rectangleSize)
                setColorBrightness(scene, scene.rectangles[RECTANGLE(index)], color, firstHPoint);
            else if (CYLINDER(index) < scene.cylinderSize)
                setColorBrightness(scene, scene.cylinders[CYLINDER(index)], color, firstHPoint);
            else if (CONE(index) < scene.coneSize)
                setColorBrightness(scene, scene.cones[CONE(index)], color, firstHPoint);
        }
        color *= 255.0;
        array[pos + 0] = color.r;
        array[pos + 1] = color.g;
        array[pos + 2] = color.b;
        array[pos + 3] = color.a;
    }
}
