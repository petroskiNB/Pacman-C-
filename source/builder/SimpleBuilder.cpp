#include "builder/SimpleBuilder.hpp"
#include "maze/Room.hpp"
#include "maze/Wall.hpp"
#include "maze/Pass.hpp"

SimpleBuilder::SimpleBuilder(float width, float height, float room_size, float offsetX, float offsetY)
    : CommonBuilder(width, height, room_size, offsetX, offsetY)
{
}

void SimpleBuilder::create_rooms(){
    int cols = static_cast<int>(m_width / m_room_size);
    int rows = static_cast<int>(m_height / m_room_size);

    m_rooms.resize(rows);
    for (int i = 0; i < rows; i++) {
        m_rooms[i].resize(cols);
        for (int j = 0; j < cols; j++) {
            auto* room = new Room(m_room_size);
            room->set_position(sf::Vector2f({ m_offsetX + j * m_room_size,
                m_offsetY + i * m_room_size }));
            m_rooms[i][j] = room;
        }
    }
}

void SimpleBuilder::set_room_sides() {
    int rows = m_rooms.size();
    if (rows == 0) return;
    int cols = m_rooms[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            Room* current = m_rooms[i][j];
            if (!current) continue;

            // Верхняя сторона (UP)
            if (i > 0 && m_rooms[i - 1][j]) {
                // Есть сосед сверху - создаем проход
                auto* pass = new Pass(*current, *m_rooms[i - 1][j]);
                current->set_side(Room::Direction::UP, pass);
            }
            else {
                // Нет соседа - стена
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::UP);
                current->set_side(Room::Direction::UP, wall);
            }

            // Нижняя сторона (DOWN)
            if (i < rows - 1 && m_rooms[i + 1][j]) {
                auto* pass = new Pass(*current, *m_rooms[i + 1][j]);
                current->set_side(Room::Direction::DOWN, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::DOWN);
                current->set_side(Room::Direction::DOWN, wall);
            }

            // Левая сторона (LEFT)
            if (j > 0 && m_rooms[i][j - 1]) {
                auto* pass = new Pass(*current, *m_rooms[i][j - 1]);
                current->set_side(Room::Direction::LEFT, pass);
            }
            else {
                auto* wall = new Wall(*current);
                wall->set_direction(Room::Direction::LEFT);
                current->set_side(Room::Direction::LEFT, wall);
            }

            // Правая сторона (RIGHT)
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