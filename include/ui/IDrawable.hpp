#pragma once
#include <SFML/Graphics.hpp>

struct IDrawable {
	virtual void draw_into(sf::RenderWindow& window) const = 0;
	virtual ~IDrawable() = default;
};