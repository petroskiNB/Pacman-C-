#include "maze/Maze.hpp"
#include "maze/Room.hpp"

Maze::Maze(std::vector<std::unique_ptr<Room>> rooms)
    : m_rooms(std::move(rooms))
{
    m_room_ptrs.reserve(m_rooms.size());
    for (const auto& room : m_rooms) {
        m_room_ptrs.push_back(room.get());
    }
}

void Maze::draw_into(sf::RenderWindow& window) const {
    for (const auto& room : m_rooms) {
        room->draw_into(window);
    }
}

const std::vector<Room*>& Maze::get_rooms() const {
    return m_room_ptrs;
}