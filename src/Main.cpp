/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Main
*/

#include <cstdio>
#include <unistd.h>
#include <iostream>

#include "Main.hpp"

bool checkArgs(int argc, char **argv) {
    if (argc < 2 || access(argv[1], F_OK) == -1 ||
        std::string(argv[1]) == "-help") {
        std::cout << "USAGE:" <<
        std::endl << "\t./raytracer scene_file" <<
        std::endl << "\n\tscene_file: scene configuration file" <<
        std::endl << "\nDESCRIPTION:" <<
        std::endl << "\tRaytracing program that displayd the given scene shapes" <<
        std::endl << "\tby using raytracing technology";
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    if (!checkArgs(argc, argv))
        return 84;
    rayTracer(argv[1]);
    return 0;
}
