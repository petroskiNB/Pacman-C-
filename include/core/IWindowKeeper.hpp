#pragma once
#include <SFML/Graphics.hpp>

class IWindowKeeper {
public:
    virtual ~IWindowKeeper() = default;

protected:
    explicit IWindowKeeper(const sf::VideoMode& mode, const std::string& title);

    virtual void event_handling() = 0;
    virtual void update() = 0;
    virtual void render() = 0;

protected:
    sf::RenderWindow m_window;
};