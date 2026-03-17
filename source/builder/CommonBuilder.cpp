#include "builder/CommonBuilder.hpp"
#include "maze/Room.hpp"
#include "maze/Wall.hpp"
#include "maze/Pass.hpp"
#include "entities/Pacman.hpp"
#include "entities/Food.hpp"
#include "entities/Enemy.hpp"
#include <cstdlib>
#include <ctime>
#include <algorithm>

CommonBuilder::CommonBuilder(float width, float height, float room_size, float offsetX, float offsetY)
    : m_width(width)
    , m_height(height)
    , m_room_size(room_size)
    , m_game_state(nullptr)
    , m_offsetX(offsetX)    // ДОБАВИТЬ
    , m_offsetY(offsetY)    // ДОБАВИТЬ
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void CommonBuilder::create_context(float dynamic_objects_ratio) {
    std::vector<Room*> free_rooms;
    for (auto& row : m_rooms) {
        for (auto* room : row) {
            if (room) {
                free_rooms.push_back(room);
            }
        }
    }

    if (free_rooms.empty()) return;

    // Размещаем Пакмана
    int pacman_index = rand() % free_rooms.size();
    Room* pacman_room = free_rooms[pacman_index];

    m_pacman = std::make_unique<Pacman>();  // СОХРАНЯЕМ В БИЛДЕРЕ!
    m_pacman->set_location(pacman_room);

    free_rooms.erase(free_rooms.begin() + pacman_index);

    // Размещаем врагов
    int total_rooms = free_rooms.size();
    int enemy_count = static_cast<int>(total_rooms * dynamic_objects_ratio);

    for (int i = 0; i < enemy_count && !free_rooms.empty(); ++i) {
        int enemy_index = rand() % free_rooms.size();
        Room* enemy_room = free_rooms[enemy_index];

        auto enemy = std::make_unique<Enemy>();
        enemy->set_location(enemy_room);
        m_context.add_dynamic_object(std::move(enemy));

        free_rooms.erase(free_rooms.begin() + enemy_index);
    }

    // Все оставшиеся комнаты заполняем едой
    for (Room* room : free_rooms) {
        auto food = std::make_unique<Food>();
        food->set_location(room);
        m_context.add_static_object(std::move(food));
    }
}

void CommonBuilder::create_state(IStateManager& state_manager, sf::VideoMode mode, std::string window_title) {
    m_game_state = new GameState(state_manager, mode, window_title);
}

void CommonBuilder::set_all_to_state() {
    if (!m_game_state) return;

    std::vector<std::unique_ptr<Room>> room_ptrs;
    for (auto& row : m_rooms) {
        for (auto* room : row) {
            if (room) {
                room_ptrs.push_back(std::unique_ptr<Room>(room));
            }
        }
    }

    auto maze = std::make_unique<Maze>(std::move(room_ptrs));
    m_game_state->set_maze(std::move(maze));

    // ПЕРЕДАЕМ И КОНТЕКСТ, И ПАКМАНА
    auto context = std::make_unique<GameContext>(m_context);
    m_game_state->set_context(std::move(context), std::move(m_pacman));
}

GameState* CommonBuilder::get_game() {
    return m_game_state;
}