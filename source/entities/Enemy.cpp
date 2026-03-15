#include "entities/Enemy.hpp"
#include "maze/Room.hpp"
#include "maze/IRoomSide.hpp"
#include "events/IVisitor.hpp"
#include <cstdlib>
#include "events/IGameEvent.hpp"

void Enemy::set_location(Room* ptr_room) {
    m_ptr_room = ptr_room;
    prepare_for_drawing();
}

Room* Enemy::get_location() const {
    return m_ptr_room;
}

void Enemy::prepare_for_drawing() {
    if (!m_ptr_room) return;

    float roomSize = m_ptr_room->get_size();
    float enemySize = roomSize * 0.7f;

    sf::Vector2f roomPos = m_ptr_room->get_position();

    m_shape.setRadius(enemySize / 2.0f);
    m_shape.setFillColor(sf::Color(255, 50, 0));

    m_shape.setPosition(sf::Vector2f{
        roomPos.x + (roomSize - enemySize) / 2.0f,
        roomPos.y + (roomSize - enemySize) / 2.0f
        });
}

void Enemy::draw_into(sf::RenderWindow& window) const {
    window.draw(m_shape);
}

std::unique_ptr<IDynamicEntity> Enemy::clone() const {
    return std::make_unique<Enemy>(*this);
}

void Enemy::action() {
    if (!m_ptr_room) return;

    // Проверяем, прошло ли достаточно времени для следующего движения
    if (m_moveClock.getElapsedTime().asMilliseconds() < MOVE_DELAY) {
        return;  // еще не время двигаться
    }

    // Выбираем случайное направление
    int dir = rand() % 4;
    Room::Direction direction = static_cast<Room::Direction>(dir);

    // Пытаемся переместиться
    IRoomSide* side = m_ptr_room->get_side(direction);
    if (side) {
        side->enter(this);
    }

    // Перезапускаем таймер
    m_moveClock.restart();
}

std::unique_ptr<IGameEvent> Enemy::accept(IVisitor* ptr_visitor) {
    if (ptr_visitor) {
        return ptr_visitor->visit(this);
    }
    return nullptr;
}