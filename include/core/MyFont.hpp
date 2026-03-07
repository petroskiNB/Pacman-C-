#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class MyFont {
public:
    static sf::Font& Instance();

private:
    MyFont();
    ~MyFont() = default;
    MyFont(const MyFont&) = delete;
    MyFont& operator=(const MyFont&) = delete;
    sf::Font m_font;
};