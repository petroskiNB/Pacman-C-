#include "maze/Pass.hpp"
#include "entities/IEntity.hpp"
#include "maze/Room.hpp"

Pass::Pass(Room& room1, Room& room2)
    : m_room1(room1)
    , m_room2(room2)
{
}

void Pass::enter(IEntity* entity) {
    if (!entity) return;

    Room* currentRoom = entity->get_location();
    if (!currentRoom) return;

    if (currentRoom == &m_room1) {
        entity->set_location(&m_room2);
    }
    else if (currentRoom == &m_room2) {
        entity->set_location(&m_room1);
    }
}

Room::Direction Pass::get_direction() const {
    // Для прохода направление не определено (или можно вычислить по положению комнат)
    // Пока возвращаем INVALID
    return Room::Direction::INVALID;
}

void Pass::prepare_for_drawing() {
    // Pass ничего не готовит к отрисовке
}

void Pass::draw_into(sf::RenderWindow& /*window*/) const {
    // Pass ничего не рисует
}