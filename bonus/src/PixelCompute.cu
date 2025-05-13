/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include "PixelCompute.cuh"

namespace rt
{
    __device__ bool isBlocked(const Scene &scene, Ray3D &shadowRay,
        const Sphere3D &obj, const LightSource &light)
    {
        for (size_t i = 0; i < scene.objSize; i += 1) {
            if (scene.objs[i].getColor() == obj.getColor()
                && scene.objs[i].getOrigin() == obj.getOrigin()) {
                continue;
            }
            Point blockPoint;
            if (scene.objs[i].hits(shadowRay, blockPoint, 2)
                && Vector(blockPoint - light.getOrigin()).length() < shadowRay.direction.length())
                return true;
        }
        return false;
    }

    __device__ void setColorBrightness(Color &color, const Point &hPoint,
        const Scene &scene, const Sphere3D &obj, double ambiantLight)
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
                if (not isBlocked(scene, shadowRay, obj, scene.lights[i])) {
                    incidence = obj.getNormal(hPoint).getIncidence(shadowVec) - 90;
                    ambiantLight = scene.lights[i].brightness * (incidence / 90) > ambiantLight
                        ? scene.lights[i].brightness * (incidence / 90) : ambiantLight;
                }
            }
        }
        color *= ambiantLight;
    }

    __global__ void PixelCompute(const Scene &scene, u_int8_t *array, size_t &start)
    {
        double ambiant_light = 0.30;
        double height = scene.cam.screen.height.y;
        double width = scene.cam.screen.width.x;
        double x(blockIdx.x);
        double y(threadIdx.x);
        double vecLenght = 0;
        int pos(y * width + x);
        bool hasHit = false;
        size_t index = 0;
        Color color;
        Point firstHPoint;
        Ray3D camRay = scene.cam.ray(x, y + start, width, height);

        for (size_t i = 0; i < scene.objSize; ++i) {
            Point hPoint;
            if (scene.objs[i].hits(camRay, hPoint, 2)) {
                if (vecLenght == 0 || Vector(hPoint - scene.cam.origin).length() < vecLenght) {
                    color = scene.objs[i].getColor();
                    index = i;
                    hasHit = true;
                    firstHPoint = hPoint;
                    vecLenght = Vector(hPoint - scene.cam.origin).length();
                }
            }
        }
        if (hasHit)
            setColorBrightness(color, firstHPoint, scene, scene.objs[index], ambiant_light);
        array[pos * 4 + 0] = color.r;
        array[pos * 4 + 1] = color.g;
        array[pos * 4 + 2] = color.b;
        array[pos * 4 + 3] = color.a;
    }
}
