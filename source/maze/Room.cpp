#include "maze/Room.hpp"
#include "maze/IRoomSide.hpp"
#include "entities/IEntity.hpp"
#include <algorithm>

Room::Room(float size)
    : m_size(size)
    , m_position(0, 0)
    , m_sides{ nullptr, nullptr, nullptr, nullptr }
{
    m_rectangle.setSize(sf::Vector2f{ size, size });
    m_rectangle.setFillColor(sf::Color::White);
    m_rectangle.setOutlineColor(sf::Color::Black);
    m_rectangle.setOutlineThickness(1);
}

Room::~Room() {
    // Room не удаляет стороны и сущности (агрегация)
}

void Room::set_position(sf::Vector2f pos) {
    m_position = pos;
    m_rectangle.setPosition(pos);
}

sf::Vector2f Room::get_position() const {
    return m_position;
}

float Room::get_size() const {
    return m_size;
}

void Room::set_side(Direction dir, IRoomSide* ptr_side) {
    if (dir >= 0 && dir < 4) {
        m_sides[dir] = ptr_side;
    }
}

IRoomSide* Room::get_side(Direction dir) const {
    if (dir >= 0 && dir < 4) {
        return m_sides[dir];
    }
    return nullptr;
}

Room::Direction Room::get_direction(IRoomSide* ptr_side) const {
    for (int i = 0; i < 4; ++i) {
        if (m_sides[i] == ptr_side) {
            return static_cast<Direction>(i);
        }
    }
    return Direction::INVALID;
}

void Room::add_entity(IEntity* entity) {
    m_entities.push_back(entity);
}

void Room::remove_entity(IEntity* entity) {
    auto it = std::find(m_entities.begin(), m_entities.end(), entity);
    if (it != m_entities.end()) {
        m_entities.erase(it);
    }
}

const std::vector<IEntity*>& Room::get_entities() const {
    return m_entities;
}

void Room::draw_into(sf::RenderWindow& window) const {
    window.draw(m_rectangle);

    for (const auto* side : m_sides) {
        if (side) {
            side->draw_into(window);
        }
    }
    for (const auto* entity : m_entities) {
        if (entity) {
            entity->draw_into(window);
        }
    }
}