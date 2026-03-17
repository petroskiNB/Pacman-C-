#include "builder/ComplexBuilder.hpp"
#include "maze/Room.hpp"
#include "maze/Wall.hpp"
#include "maze/Pass.hpp"
#include <cmath>

ComplexBuilder::ComplexBuilder(float width, float height, float room_size, float offsetX, float offsetY)
    : CommonBuilder(width, height, room_size, offsetX, offsetY)
{
}

void ComplexBuilder::create_rooms() {
    int cols = static_cast<int>(m_width / m_room_size);
    int rows = static_cast<int>(m_height / m_room_size);

    m_rooms.resize(rows);
    for (int i = 0; i < rows; ++i) {
        m_rooms[i].resize(cols);
        for (int j = 0; j < cols; ++j) {
            // Создаем решетчатый лабиринт с дырками
            bool create_room = true;

            // Создаем дырки в шахматном порядке
            if ((i + j) % 3 == 0) {  // каждую третью комнату пропускаем
                create_room = false;
            }

            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                create_room = true;
            }

            if (create_room) {
                auto* room = new Room(m_room_size);
                room->set_position(sf::Vector2f{
                    m_offsetX + j * m_room_size,
                    m_offsetY + i * m_room_size
                    });
                m_rooms[i][j] = room;
            }
            else {
                m_rooms[i][j] = nullptr;  // дырка
            }
        }
    }
}
void ComplexBuilder::set_room_sides() {
    int rows = m_rooms.size();
    if (rows == 0) return;
    int cols = m_rooms[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            Room* current = m_rooms[i][j];
            if (!current) continue;  // пропускаем дырки

            // Для каждой стороны проверяем наличие соседа
            // Верх
            if (i > 0 && m_rooms[i - 1][j]) {
                auto* pass = new Pass(*current, *m_rooms[i - 1][j]);
                current->set_side(Room::Direction::UP, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::UP);
                current->set_side(Room::Direction::UP, wall);
            }

            // Низ
            if (i < rows - 1 && m_rooms[i + 1][j]) {
                auto* pass = new Pass(*current, *m_rooms[i + 1][j]);
                current->set_side(Room::Direction::DOWN, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::DOWN);
                current->set_side(Room::Direction::DOWN, wall);
            }

            // Лево
            if (j > 0 && m_rooms[i][j - 1]) {
                auto* pass = new Pass(*current, *m_rooms[i][j - 1]);
                current->set_side(Room::Direction::LEFT, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::LEFT);
                current->set_side(Room::Direction::LEFT, wall);
            }

            // Право
            if (j < cols - 1 && m_rooms[i][j + 1]) {
                auto* pass = new Pass(*current, *m_rooms[i][j + 1]);
                current->set_side(Room::Direction::RIGHT, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::RIGHT);
                current->set_side(Room::Direction::RIGHT, wall);
            }
        }
    }
}