#pragma once
#include "maze/IRoomSide.hpp"
#include <SFML/Graphics.hpp>

class Wall: public IRoomSide {
public:
	explicit Wall(Room& room);
	void enter(IEntity* entity) override;
	void prepare_for_drawing() override;
	void draw_into(sf::RenderWindow& window) const override;
	Room::Direction get_direction() const override;
	void set_direction(Room::Direction dir);
private:
	Room& m_room;
	sf::Vertex m_line[2];
	Room::Direction m_direction;
};