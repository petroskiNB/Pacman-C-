#include "core/IWindowKeeper.hpp"

IWindowKeeper::IWindowKeeper(const sf::VideoMode& mode, const std::string& title)
    : m_window(mode, title)
{
}