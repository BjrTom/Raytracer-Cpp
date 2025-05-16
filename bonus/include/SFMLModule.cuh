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
#include "Vector.cuh"

#define TIME(start, actual) (actual - start) / (double)CLOCKS_PER_SEC
#define FPS 60


class SFMLModule {
public:
    SFMLModule(const std::string &title, size_t x, size_t y):
        _window(sf::VideoMode(x, y), title, sf::Style::Titlebar), _clock(std::clock()), _close(false)
        {
            sf::Event event;

            this->_window.pollEvent(event);
            this->_x = event.mouseMove.x;
            this->_y = event.mouseMove.y;
        }
    ~SFMLModule() { this->_window.close(); }

    bool isOpen() const
    { return not this->_close; }

    void pollEvents(rt::Camera &cam)
    {
        sf::Event event;
        rt::Vector center((cam.screen.pointAt(cam.screen.width.length() / 2, cam.screen.height.length() / 2) - cam.getOrigin()));

        while (this->_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                this->_close = true;
            else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape)
                    this->_close = true;
                else if (event.key.code == sf::Keyboard::W)
                    cam.translate(center.normalize());
                else if (event.key.code == sf::Keyboard::S)
                    cam.translate(center.normalize() * -1);
                else if (event.key.code == sf::Keyboard::D)
                    cam.translate(center.rotate({0, 1, 0}, TO_RADIAN(90)).normalize());
                else if (event.key.code == sf::Keyboard::A)
                    cam.translate(center.rotate({0, 1, 0}, TO_RADIAN(-90)).normalize());
                else if (event.key.code == sf::Keyboard::Tab)
                    cam.translate({0, 1, 0});
                else if (event.key.code == sf::Keyboard::Space)
                    cam.translate({0, -1, 0});
                else if (event.key.code == sf::Keyboard::Q)
                    cam.rotate({0, 1, 0}, TO_RADIAN(-1));
                else if (event.key.code == sf::Keyboard::E)
                    cam.rotate({0, 1, 0}, TO_RADIAN(1));
                else if (event.key.code == sf::Keyboard::Z)
                    cam.rotate({1, 0, 0}, TO_RADIAN(-1));
                else if (event.key.code == sf::Keyboard::X)
                    cam.rotate({1, 0, 0}, TO_RADIAN(1));
            }
        }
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
    bool _close;
    double _x;
    double _y;
};
