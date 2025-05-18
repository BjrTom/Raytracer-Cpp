/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** SFMLModule
*/

#pragma once

#include <functional>
#include <string>
#include <ctime>
#include<mutex>
#include <map>

#include <SFML/Graphics.hpp>

#include "Color.cuh"
#include "Camera.cuh"
#include "Vector.cuh"

#define λ_KEY(key, args...) sf::Keyboard::Key::key, [&](args)
#define TIME(start, actual) (actual - start) / (double)CLOCKS_PER_SEC
#define FPS 60


class SFMLModule {
public:
    SFMLModule(std::mutex &mutex, const std::string &title, size_t x, size_t y):
        _window(sf::VideoMode(x, y), title, sf::Style::Titlebar), _clock(std::clock()), _mutex(mutex), _close(false),
        _move({
            { λ_KEY(Escape, rt::Camera &, rt::Vector &){ this->_close = true; } },
            { λ_KEY(W, rt::Camera &cam, rt::Vector &center){ cam.translate(rt::Vector(center.x, 0, center.z).normalize() * 2); } },
            { λ_KEY(S, rt::Camera &cam, rt::Vector &center){ cam.translate(rt::Vector(center.x, 0, center.z).normalize() * -2); } },
            { λ_KEY(Tab, rt::Camera &cam, rt::Vector &){ cam.translate({0, 1, 0}); } },
            { λ_KEY(Space, rt::Camera &cam, rt::Vector &){ cam.translate({0, -1, 0}); } },
            { λ_KEY(A, rt::Camera &cam, rt::Vector &center){
                rt::Vector temp(center.rotate({0, 1, 0}, TO_RADIAN(90)));
                cam.translate(rt::Vector(temp.x, 0, temp.z).normalize() * -2);
            } },
            { λ_KEY(D, rt::Camera &cam, rt::Vector &center){
                rt::Vector temp(center.rotate({0, 1, 0}, TO_RADIAN(90)));
                cam.translate(rt::Vector(temp.x, 0, temp.z).normalize() * 2);
            } },
            { λ_KEY(Q, rt::Camera &cam, rt::Vector &){ cam.rotate({0, -1, 0}, TO_RADIAN(2)); } },
            { λ_KEY(E, rt::Camera &cam, rt::Vector &){ cam.rotate({0, 1, 0}, TO_RADIAN(2)); } },
            { λ_KEY(Z, rt::Camera &cam, rt::Vector &center){ cam.rotate({-center.z, 0, center.x}, TO_RADIAN(2)); } },
            { λ_KEY(X, rt::Camera &cam, rt::Vector &center){ cam.rotate({center.z, 0, -center.x}, TO_RADIAN(2)); } },
            { λ_KEY(Up, rt::Camera &cam, rt::Vector &center){ cam.screen.translate(center * -10); } },
            { λ_KEY(Down, rt::Camera &cam, rt::Vector &center){ cam.screen.translate(center * 10); } }
        }) { this->_window.setVerticalSyncEnabled(true); }
    ~SFMLModule() { this->_window.close(); }

    bool isOpen() const
    { return not this->_close; }

    void pollEvents(rt::Camera &cam)
    {
        sf::Event event;
        rt::Vector center((cam.screen.pointAt(cam.screen.width.length() / 2,
            cam.screen.height.length() / 2) - cam.origin).normalize());

        while (this->_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                this->_close = true;
            else if (event.type == sf::Event::KeyPressed
                and this->_move.contains(event.key.code))
                this->_move.at(event.key.code)(cam, center);
        }
    }

    void display(const uint8_t *pixels)
    {
        std::clock_t cur(std::clock());

        if (TIME(this->_clock, cur) < 1.0 / FPS)
            return;
        {
            std::lock_guard<std::mutex> guard(this->_mutex);
            this->_image.create(this->_window.getSize().x, this->_window.getSize().y, pixels);
        }
        this->_texture.loadFromImage(this->_image);
        this->_sprite.setTexture(this->_texture, true);
        this->_window.clear();
        this->_window.draw(this->_sprite);
        this->_window.display();
        this->_clock = cur;
    }

private:
    sf::RenderWindow _window;
    sf::Sprite _sprite;
    sf::Texture _texture;
    sf::Image _image;
    std::clock_t _clock;
    std::mutex &_mutex;
    bool _close;
    std::map<sf::Keyboard::Key, std::function<void (rt::Camera &, rt::Vector &)>> _move;
};
