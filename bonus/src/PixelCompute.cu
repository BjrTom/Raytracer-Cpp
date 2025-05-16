/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cmath>
#include "PixelCompute.cuh"

#define ERROR_MARGIN 1.0e-7
#define ISCLOSE(hit, light) std::abs(hit.x - light.x) < ERROR_MARGIN \
                        && std::abs(hit.y - light.y) < ERROR_MARGIN \
                        && std::abs(hit.z - light.z) < ERROR_MARGIN
#define SPHERE(x) x
#define PLANE(x) SPHERE(x) - scene.sphereSize
#define TRIANGLE(x) PLANE(x) - scene.planeSize
#define CYLINDER(x) TRIANGLE(x) - scene.triangleSize
#define CONE(x) CYLINDER(x) - scene.cylinderSize


namespace rt
{
    template<typename T, typename U>
    __device__ bool block(const U &otherObj, const T &obj, const Ray &shadowRay, const LightSource &light)
    {
        Point blockPoint;

        if (otherObj.getColor() == obj.getColor()
            and otherObj.getOrigin() == obj.getOrigin())
            return false;

        return (otherObj.hits(shadowRay, blockPoint, 2)
            and Vector(blockPoint - light.getOrigin()).length() < shadowRay.direction.length()
            and ISCLOSE(shadowRay.direction.normalize(), Vector(blockPoint - light.getOrigin()).normalize()));
    }

    template<typename T>
    __device__ bool isBlocked(const scene &scene, const T &obj, const Ray &shadowRay, const LightSource &light)
    {
        for (size_t i = 0;; i += 1) {
            if (SPHERE(i) < scene.sphereSize) {
                if (block(scene.spheres[SPHERE(i)], obj, shadowRay, light)) return true;
            } else if (PLANE(i) < scene.planeSize) {
                if (block(scene.planes[PLANE(i)], obj, shadowRay, light)) return true;
            // } else if (TRIANGLE(i) < scene.triangleSize) {
            //     if (block(scene.triangles[TRIANGLE(i)], obj, shadowRay, light)) return true;
            // } else if (CYLINDER(i) < scene.cylinderSize) {
            //     if (block(scene.cylinders[CYLINDER(i)], obj, shadowRay, light)) return true;
            // } else if (CONE(i) < scene.coneSize) {
            //     if (block(scene.cones[CONE(i)], obj, shadowRay, light)) return true;
            } else return false;
        }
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
                and ISCLOSE(hPoint, lightHPoint)) {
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
        Point &firstHPoint, double &vecLenght, ssize_t &index, size_t i)
    {
        Point hPoint;

        if (obj.hits(camRay, hPoint, 2)
            and ISCLOSE(camRay.direction.normalize(), Vector(hPoint - scene.cam.getOrigin()).normalize())) {
            if (vecLenght == 0 || Vector(hPoint - scene.cam.getOrigin()).length() < vecLenght) {
                color = obj.getColor();
                index = i;
                firstHPoint = hPoint;
                vecLenght = Vector(hPoint - scene.cam.getOrigin()).length();
            }
        }
    }

    __global__ void PixelCompute(const scene &scene, u_int8_t *array, size_t &start)
    {
        double ambiant_light = 0.30;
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
            // else if (TRIANGLE(i) < scene.triangleSize)
            //     checkHit(scene, scene.triangles[TRIANGLE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            // else if (CYLINDER(i) < scene.cylinderSize)
            //     checkHit(scene, scene.cylinders[CYLINDER(i)], color, camRay, firstHPoint, vecLenght, index, i);
            // else if (CONE(i) < scene.coneSize)
            //     checkHit(scene, scene.cones[CONE(i)], color, camRay, firstHPoint, vecLenght, index, i);
            else break;
        }
        if (index != -1) {
            if (SPHERE(index) < scene.sphereSize)
                setColorBrightness(scene, scene.spheres[SPHERE(index)], color, firstHPoint, ambiant_light);
            else if (PLANE(index) < scene.planeSize)
                setColorBrightness(scene, scene.planes[PLANE(index)], color, firstHPoint, ambiant_light);
            // else if (TRIANGLE(index) < scene.triangleSize)
            //     setColorBrightness(scene, scene.triangles[TRIANGLE(index)], color, firstHPoint, ambiant_light);
            // else if (CYLINDER(index) < scene.cylinderSize)
            //     setColorBrightness(scene, scene.cylinders[CYLINDER(index)], color, firstHPoint, ambiant_light);
            // else if (CONE(index) < scene.coneSize)
            //     setColorBrightness(scene, scene.cones[CONE(index)], color, firstHPoint, ambiant_light);
        }
        array[pos + 0] = color.r;
        array[pos + 1] = color.g;
        array[pos + 2] = color.b;
        array[pos + 3] = color.a;
    }
}
