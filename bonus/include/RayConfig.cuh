/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RayConfig
*/

#pragma once

#include <string>
#include <libconfig.h++>
#include <exception>
#include <vector>

#include "PrimitiveFactory.cuh"
#include "LightFactory.cuh"
#include "Camera.cuh"

class RayConfig {
    public:
        RayConfig(const std::string &filename);

        template <class T, class Factory>
        bool getObject(std::vector<std::unique_ptr<T>> &hittables, Factory &factory,
            const libconfig::Setting &object, std::unique_ptr<T> (Factory::*creator)(const Values &))
        {
            std::map<std::string, std::vector<double>> settings;

            for (int i = 0; i < object.getLength(); i++) {
                auto &var = object[i];
                std::string name = var.getName();
                std::vector<double> values;

                if (var.isArray()) {
                    for (int j = 0; j < var.getLength(); j++)
                        values.push_back(var[j]);
                    settings.emplace(name, values);
                }
                if (var.isNumber()) {
                    values.push_back(double(var));
                    settings.emplace(name, values);
                }
            }
            if (object.getLength() == 0)
                return false;
            hittables.push_back((factory.*creator)(settings));
            return true;
        }

        template<class T, class Factory>
        bool getObjectList(std::vector<std::unique_ptr<T>> &hittables, Factory &factory,
            const libconfig::Setting &parent, const std::string &type,
            std::unique_ptr<T> (Factory::*creator)(const Values &))
        {
            if (!parent.exists(type) || !parent[type.c_str()].isList())
                return false;
            auto &objects = parent[type.c_str()];
            for (int i = 0; i < objects.getLength(); i++)
                try {
                    getObject<T, Factory>(hittables, factory, objects[i], creator);
                } catch (ParseError &e) {
                    throw ParseError("at line " + std::to_string(objects[i].getSourceLine()) + ": " + e.what());
                }
            return true;
        }

        template<class T>
        std::vector<std::unique_ptr<T>> &readPrimitives(
            std::vector<std::unique_ptr<T>> &vec, const std::string &type,
            std::unique_ptr<T> (PrimitiveFactory::*creator)(const Values &))
        {
            if (!_cfg.exists("primitives") || !_cfg.getRoot()["primitives"].isAggregate())
                throw ParseError("No primitives");
            auto &primitives = _cfg.getRoot()["primitives"];
            getObjectList<T, PrimitiveFactory>(vec, _PFactory, primitives, type, creator);
            return vec;
        }

        template<class T>
        std::vector<std::unique_ptr<T>> &readLights(
            std::vector<std::unique_ptr<T>> &vec, const std::string &type,
            std::unique_ptr<T> (LightFactory::*creator)(const Values &))
        {
            if (!_cfg.exists("lights") || !_cfg.getRoot()["lights"].isAggregate())
                throw ParseError("No lights");
            auto &lights = _cfg.getRoot()["lights"];
            getObjectList<T, LightFactory>(vec, _LFactory, lights, type, creator);
            return vec;
        }

        rt::Camera readCamera();
        std::unique_ptr<rt::AmbientLight> readAmbientLight();
        bool getModelList(std::vector<std::unique_ptr<rt::Triangle>> &triangles,
            std::vector<std::unique_ptr<rt::Rectangle>> &rectangles);
    private:
        libconfig::Config _cfg;
        std::string _filename;
        PrimitiveFactory _PFactory;
        LightFactory _LFactory;
};
