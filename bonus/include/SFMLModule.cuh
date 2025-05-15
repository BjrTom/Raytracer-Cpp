/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** SFMLModule
*/

#pragma once

#include <string>
#include <ctime>

#include <SFML/Graphics.hpp>

#include "Color.cuh"
#include "Camera.cuh"

#define TIME(start, actual) (actual - start) / (double)CLOCKS_PER_SEC
#define FPS 60


class SFMLModule {
public:
    SFMLModule(const std::string &title, size_t x, size_t y):
        _window(sf::VideoMode(x, y), title, sf::Style::Titlebar), _clock(std::clock()) {}
    ~SFMLModule() { this->_window.close(); }

    bool pollEvents(rt::Camera &cam)
    {
        sf::Event event;

        if (!this->_window.pollEvent(event))
            return false;
        if (event.type == sf::Event::Closed)
            return true;
        else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Q)
                return true;
            else if (event.key.code == sf::Keyboard::W)
                cam.rotate({0, 1, 0}, TO_RADIAN(1));
        }
        return false;
    }

    void display(const uint8_t *pixels)
    {
        std::clock_t cur(std::clock());

        if (TIME(this->_clock, cur) < 1.0 / FPS)
            return;
        sf::Image image;
        sf::Texture texture;
        sf::Sprite sprite;

        image.create(this->_window.getSize().x, this->_window.getSize().y, pixels);
        texture.loadFromImage(image);
        sprite.setTexture(texture, true);
        this->_window.clear();
        this->_window.draw(sprite);
        this->_window.display();
        this->_clock = cur;
    }

private:
    sf::RenderWindow _window;
    std::clock_t _clock;
};
