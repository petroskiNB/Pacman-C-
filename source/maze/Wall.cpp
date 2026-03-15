#include "maze/Wall.hpp"
#include "entities/IEntity.hpp"
#include "maze/Room.hpp"
Wall::Wall(Room& room)
    : m_room(room)
    , m_direction(Room::Direction::INVALID)
{
}

void Wall::enter(IEntity* /*entity*/) {
    // Стена - ничего не делаем, сущность остается на месте
}

Room::Direction Wall::get_direction() const {
    return m_direction;
}

void Wall::set_direction(Room::Direction dir) {
    m_direction = dir;
}

void Wall::prepare_for_drawing() {
    sf::Vector2f roomPos = m_room.get_position();
    float roomSize = m_room.get_size();

    // Рисуем стену в зависимости от направления
    switch (m_direction) {
    case Room::Direction::UP:
        m_line[0].position = roomPos;
        m_line[1].position = sf::Vector2f{ roomPos.x + roomSize, roomPos.y };
        break;
    case Room::Direction::DOWN:
        m_line[0].position = sf::Vector2f{ roomPos.x, roomPos.y + roomSize };
        m_line[1].position = sf::Vector2f{ roomPos.x + roomSize, roomPos.y + roomSize };
        break;
    case Room::Direction::LEFT:
        m_line[0].position = roomPos;
        m_line[1].position = sf::Vector2f{ roomPos.x, roomPos.y + roomSize };
        break;
    case Room::Direction::RIGHT:
        m_line[0].position = sf::Vector2f{ roomPos.x + roomSize, roomPos.y };
        m_line[1].position = sf::Vector2f{ roomPos.x + roomSize, roomPos.y + roomSize };
        break;
    default:
        break;
    }
}

void Wall::draw_into(sf::RenderWindow& window) const {
    if (m_direction != Room::Direction::INVALID) {
        window.draw(m_line, 2, sf::PrimitiveType::Lines);
    }
}