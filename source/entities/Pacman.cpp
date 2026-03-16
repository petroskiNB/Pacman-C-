#include "entities/Pacman.hpp"
#include "maze/Room.hpp"
#include "maze/IRoomSide.hpp"
#include "events/DeleteStaticEntity.hpp"
#include "events/LostGame.hpp"
#include <memory>
#include "entities/Food.hpp"
#include "entities/Enemy.hpp"
#include <iostream>
#include "maze/Pass.hpp"
#include "maze/Wall.hpp"

void Pacman::set_location(Room* ptr_room) {
    m_ptr_room = ptr_room;
    prepare_for_drawing();
}

Room* Pacman::get_location() const {
    return m_ptr_room;
}

void Pacman::prepare_for_drawing() {
    if (!m_ptr_room) return;

    float roomSize = m_ptr_room->get_size();
    float pacmanSize = roomSize * 0.8f;

    sf::Vector2f roomPos = m_ptr_room->get_position();

    m_shape.setRadius(pacmanSize / 2.0f);
    m_shape.setFillColor(sf::Color(250, 150, 0));  // оранжевый

    m_shape.setPosition(sf::Vector2f{roomPos.x + (roomSize - pacmanSize) / 2.0f, roomPos.y + (roomSize - pacmanSize) / 2.0f });
}

void Pacman::draw_into(sf::RenderWindow& window) const {
    window.draw(m_shape);
}

void Pacman::move(Room::Direction direction) {
    if (!m_ptr_room) {
        std::cout << "ERROR: m_ptr_room is null!" << std::endl;
        return;
    }

    IRoomSide* side = m_ptr_room->get_side(direction);
    if (!side) {
        std::cout << "ERROR: No side in direction " << direction << std::endl;
        return;
    }
    side->enter(this);
}

std::unique_ptr<IGameEvent> Pacman::visit(Food* ptr_food) {
    if (!ptr_food) return nullptr;

    if (ptr_food->get_location() == this->get_location()) {
        return std::make_unique<DeleteStaticEntity>(ptr_food);
    }

    return nullptr;
}

std::unique_ptr<IGameEvent> Pacman::visit(Enemy* ptr_enemy) {
    if (!ptr_enemy) return nullptr;

    if (ptr_enemy->get_location() == this->get_location()) {
        return std::make_unique<LostGame>();
    }

    return nullptr;
}