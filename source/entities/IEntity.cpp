#include "entities/IEntity.hpp"
#include "maze/Room.hpp"

void IEntity::set_location(Room* ptr_room) {
    m_ptr_room = ptr_room;
    prepare_for_drawing();
}

Room* IEntity::get_location() const {
    return m_ptr_room;
}