/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include "PixelCompute.cuh"

#define ERROR_MARGIN 0.1

namespace rt
{
    template<typename T, typename U>
    __device__ bool block(const U &check, const T &obj, const Ray3D &shadowRay, const LightSource &light)
    {
        Point blockPoint;

        if (check.getColor() == obj.getColor() and check.getOrigin() == obj.getOrigin())
            return false;

        return (check.hits(shadowRay, blockPoint, 2)
            and Vector(blockPoint - light.getOrigin()).length() < shadowRay.direction.length());
    }

    template<typename T>
    __device__ bool isBlocked(const Scene &scene, const T &obj, const Ray3D &shadowRay, const LightSource &light)
    {
        for (size_t i = 0; i < scene.sphereSize + scene.planeSize + scene.triangleSize; i += 1)
            if (i < scene.sphereSize)
                if (block(scene.spheres[i], obj, shadowRay, light)) return true;
            else if (i - scene.sphereSize < scene.planeSize)
                if (block(scene.planes[i - scene.sphereSize], obj, shadowRay, light)) return true;
            else
                if (block(scene.triangles[i - scene.sphereSize - scene.planeSize], obj, shadowRay, light)) return true;
        return false;
    }

    template<typename T>
    __device__ void setColorBrightness(const Scene &scene, const T &obj,
        Color &color, const Point &hPoint, double ambiantLight)
    {
        double incidence = 0;

        for (size_t i = 0; i < scene.lightSize; i += 1) {
            Vector shadowVec = hPoint - scene.lights[i].getOrigin();
            Ray3D shadowRay(scene.lights[i].getOrigin(), shadowVec);
            Point lightHPoint;
            if (not obj.hits(shadowRay, lightHPoint, 2))
                return;
            if (std::abs(hPoint.x - lightHPoint.x) < ERROR_MARGIN
                && std::abs(hPoint.y - lightHPoint.y) < ERROR_MARGIN
                && std::abs(hPoint.z - lightHPoint.z) < ERROR_MARGIN) {
                if (not isBlocked(scene, obj, shadowRay, scene.lights[i])) {
                    incidence = obj.getNormal(hPoint).getIncidence(shadowVec) - 90;
                    ambiantLight = scene.lights[i].brightness * (incidence / 90) > ambiantLight
                        ? scene.lights[i].brightness * (incidence / 90) : ambiantLight;
                }
            }
        }
        color *= ambiantLight;
    }

    template<typename T>
    __device__ void checkHit(const Scene &scene, const T &obj, Color &color, const Ray3D &camRay,
        Point &firstHPoint, double &vecLenght, bool &hasHit, size_t &index, size_t &i)
    {
        Point hPoint;

        if (obj.hits(camRay, hPoint, 2)) {
            if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                color = obj.getColor();
                index = i;
                hasHit = true;
                firstHPoint = hPoint;
                vecLenght = Vector(hPoint - scene.cam.origin).length();
            }
        }
    }

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start)
    {
        double ambiant_light = 0.30;
        double height = scene.cam.screen.height.y;
        double width = scene.cam.screen.width.x;
        double x = blockIdx.x;
        double y = threadIdx.x;
        double vecLenght = 0;
        int pos = y * width + x;
        bool hasHit = false;
        size_t index = 0;
        Color color;
        Point firstHPoint;
        Ray3D camRay = scene.cam.ray(x, y + start, width, height);

        for (size_t i = 0; i < scene.sphereSize + scene.planeSize + scene.triangleSize; i += 1)
            if (i < scene.sphereSize)
                checkHit(scene, scene.spheres[i], color, camRay, firstHPoint, vecLenght, hasHit, index, i);
            else if (i - scene.sphereSize < scene.planeSize)
                checkHit(scene, scene.planes[i - scene.sphereSize], color, camRay, firstHPoint, vecLenght, hasHit, index, i);
            else
                checkHit(scene, scene.triangles[i - scene.sphereSize - scene.planeSize], color, camRay, firstHPoint, vecLenght, hasHit, index, i);
        if (hasHit)
            if (index < scene.sphereSize)
                setColorBrightness(scene, scene.spheres[index], color, firstHPoint, ambiant_light);
            else if (index - scene.sphereSize < scene.planeSize)
                setColorBrightness(scene, scene.planes[index - scene.sphereSize], color, firstHPoint, ambiant_light);
            else
                setColorBrightness(scene, scene.triangles[index - scene.sphereSize - scene.planeSize], color, firstHPoint, ambiant_light);

        array[pos * 4 + 0] = color.r;
        array[pos * 4 + 1] = color.g;
        array[pos * 4 + 2] = color.b;
        array[pos * 4 + 3] = color.a;
    }
}
