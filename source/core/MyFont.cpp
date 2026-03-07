#include "core/MyFont.hpp"
#include <stdexcept>

MyFont::MyFont() {
    if (!m_font.openFromFile("assets/GebrieMonika.ttf")) {
        throw std::runtime_error("Failed to load GebrieMonika.ttf");
    }
}

sf::Font& MyFont::Instance() {
    static MyFont instance;
    return instance.m_font;
}