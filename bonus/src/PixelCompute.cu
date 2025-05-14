/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cmath>
#include "PixelCompute.cuh"

#define ERROR_MARGIN 0.1
#define ISCLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN

namespace rt
{
    template<typename T, typename U>
    __device__ bool block(const U &otherObj, const T &obj, const Ray &shadowRay, const LightSource &light)
    {
        Point blockPoint;

        if (otherObj.getColor() == obj.getColor()
            && otherObj.getOrigin() == obj.getOrigin())
            return false;

        return (otherObj.hits(shadowRay, blockPoint, 2)
            && Vector(blockPoint - light.getOrigin()).length() < shadowRay.direction.length()
            && ISCLOSE(shadowRay.direction.normalize(), Vector(blockPoint - light.getOrigin()).normalize()));
    }

    template<typename T>
    __device__ bool isBlocked(const scene &scene, const T &obj, const Ray &shadowRay, const LightSource &light)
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
    __device__ void setColorBrightness(const scene &scene, const T &obj,
        Color &color, const Point &hPoint, double pixelBrightness)
    {
        double incidence = 0;

        for (size_t i = 0; i < scene.lightSize; i += 1) {
            Vector shadowVec = hPoint - scene.lights[i].getOrigin();
            Ray shadowRay(scene.lights[i].getOrigin(), shadowVec);
            Point lightHPoint;

            if (not obj.hits(shadowRay, lightHPoint, 2))
                continue;
            if (not isBlocked(scene, obj, shadowRay, scene.lights[i])
                && ISCLOSE(hPoint, lightHPoint)) {
                Vector normal = obj.getNormal(hPoint);
                if ((Vector(obj.getOrigin() + normal) - shadowRay.origin).length()
                    > (Vector(obj.getOrigin() - normal) - shadowRay.origin).length())
                    normal *= -1;
                incidence = std::abs(obj.getNormal(hPoint).getIncidence(shadowVec) - 90);
                pixelBrightness = scene.lights[i].brightness * (incidence / 90) > pixelBrightness
                    ? scene.lights[i].brightness * (incidence / 90) : pixelBrightness;
            }
        }
        color *= pixelBrightness;
    }

    template<typename T>
    __device__ void checkHit(const scene &scene, const T &obj, Color &color, const Ray &camRay,
        Point &firstHPoint, double &vecLenght, bool &hasHit, size_t &index, size_t &i)
    {
        Point hPoint;

        if (obj.hits(camRay, hPoint, 2)
            && ISCLOSE(camRay.direction.normalize(), Vector(hPoint - scene.cam.origin).normalize())) {
            if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                color = obj.getColor();
                index = i;
                hasHit = true;
                firstHPoint = hPoint;
                vecLenght =  Vector(hPoint - scene.cam.origin).length();
            }
        }
    }

    __global__ void PixelCompute(const scene &scene, u_int8_t *array, size_t &start)
    {
        double ambiant_light = 0.30;
        double height = scene.cam.screen.height.length();
        double width = scene.cam.screen.width.length();
        double x = blockIdx.x;
        double y = threadIdx.x;
        double vecLenght = 0;
        int pos = y * width + x;
        bool hasHit = false;
        size_t index = 0;
        Color color;
        Point firstHPoint;
        Ray camRay = scene.cam.ray(x, y + start, width, height);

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
