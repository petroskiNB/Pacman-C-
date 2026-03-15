#include "entities/Food.hpp"
#include "maze/Room.hpp"
#include "events/IVisitor.hpp"
#include "events/IGameEvent.hpp"

void Food::set_location(Room* ptr_room){
	m_ptr_room = ptr_room;
	prepare_for_drawing();
}

Room* Food::get_location() const {
	return m_ptr_room;
}

void Food::prepare_for_drawing() {
    if (!m_ptr_room) return;

    float roomSize = m_ptr_room->get_size();
    float foodSize = roomSize * 0.2f;

    sf::Vector2f roomPos = m_ptr_room->get_position();

    m_shape.setRadius(foodSize / 2.0f);
    m_shape.setFillColor(sf::Color(0, 200, 100));

    m_shape.setPosition(sf::Vector2f{
        roomPos.x + (roomSize - foodSize) / 2.0f,
        roomPos.y + (roomSize - foodSize) / 2.0f
        });
}

void Food::draw_into(sf::RenderWindow& window) const {
    window.draw(m_shape);
}

std::unique_ptr<IStaticEntity> Food::clone() const {
    return std::make_unique<Food>(*this); 
}

std::unique_ptr<IGameEvent> Food::accept(IVisitor* ptr_visitor) {
    if (ptr_visitor) {
        return ptr_visitor->visit(this);
    }
    return nullptr;
}
