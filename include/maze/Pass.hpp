#pragma once
#include "maze/IRoomSide.hpp"

class Pass : public IRoomSide {
public:
	Pass(Room& room1, Room& room2);
	void prepare_for_drawing() override;
	void enter(IEntity* entity) override;
	Room::Direction get_direction() const override;
	void draw_into(sf::RenderWindow& window) const override;
private:
	Room& m_room1;
	Room& m_room2;
};