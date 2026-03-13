#pragma once
#include "ui/IDrawable.hpp"

class IPreparable : public IDrawable{
public:
	virtual ~IPreparable() = default;
	virtual void prepare_for_drawing() = 0;
	virtual void draw_into(sf::RenderWindow& window) const override = 0;
};