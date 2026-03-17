#include "states/GameState.hpp"
#include "states/SelectState.hpp"
#include "core/IStateManager.hpp"
#include "maze/Room.hpp"
#include "maze/IRoomSide.hpp"
#include "events/IGameEvent.hpp"
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <vector>

GameState::GameState(IStateManager& manager,
    const sf::VideoMode& mode,
    const std::string& title)
    : IState(manager)
    , IWindowKeeper(mode, title)
{
}

bool GameState::do_step() {
    event_handling();
    update();  // всегда вызываем update, даже если игра закончена
    render();
    return m_window.isOpen();
}

void GameState::set_maze(std::unique_ptr<Maze>&& maze) {
    m_maze = std::move(maze);
}

void GameState::set_context(std::unique_ptr<GameContext>&& context, std::unique_ptr<Pacman>&& pacman) {
    if (context && pacman) {
        m_context_manager.reset(std::move(context), std::move(pacman));
    }
}

void GameState::event_handling() {
    while (auto event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_state_manager.set_next_state(
                std::make_unique<SelectState>(
                    m_state_manager,
                    sf::VideoMode({ 400, 600 }),
                    "Select Level"
                )
            );
            m_window.close();
        }
        else if (auto* key_pressed = event->getIf<sf::Event::KeyPressed>()) {
            process_key_pressed(*key_pressed);
        }
    }
}

void GameState::process_key_pressed(const sf::Event::KeyPressed& key_event) {
    GameContext& context = m_context_manager.get_current_context();

    // Ctrl+Z - отмена действия
    if (key_event.code == sf::Keyboard::Key::Z && key_event.control) {
        m_context_manager.restore_previous_context();
        return;
    }

    // Если игра закончена - не обрабатываем управление
    if (context.get_state() != GameContext::INGAME) {
        return;
    }

    Pacman* pacman = context.get_pacman();
    if (!pacman) return;

    Room::Direction direction = Room::Direction::INVALID;

    if (key_event.code == sf::Keyboard::Key::W ||
        key_event.code == sf::Keyboard::Key::Up) {
        direction = Room::Direction::UP;
    }
    else if (key_event.code == sf::Keyboard::Key::S ||
        key_event.code == sf::Keyboard::Key::Down) {
        direction = Room::Direction::DOWN;
    }
    else if (key_event.code == sf::Keyboard::Key::A ||
        key_event.code == sf::Keyboard::Key::Left) {
        direction = Room::Direction::LEFT;
    }
    else if (key_event.code == sf::Keyboard::Key::D ||
        key_event.code == sf::Keyboard::Key::Right) {
        direction = Room::Direction::RIGHT;
    }

    if (direction != Room::Direction::INVALID) {
        m_context_manager.save_current_context();
        pacman->move(direction);
    }
}

void GameState::update() {
    try {
        GameContext& context = m_context_manager.get_current_context();
        if (context.get_state() != GameContext::INGAME) {
            if (m_endGameClock.getElapsedTime().asSeconds() > 3.0f) {
                m_state_manager.set_next_state(
                    std::make_unique<SelectState>(
                        m_state_manager,
                        sf::VideoMode({ 400, 600 }),
                        "Select Level"
                    )
                );

            }
            return; 
        }

        // Обновляем врагов
        for (auto* entity : context.get_dynamic_objects()) {
            if (entity) {
                entity->action();
            }
        }

        // Обрабатываем взаимодействия
        process_entities_interactions();

    }
    catch (const std::exception& e) {
        std::cerr << "Error in update: " << e.what() << std::endl;
    }
}

void GameState::process_entities_interactions() {
    GameContext& context = m_context_manager.get_current_context();
    Pacman* pacman = context.get_pacman();

    if (!pacman || context.get_state() != GameContext::INGAME) {
        return;
    }

    // Сохраняем текущее состояние для проверки изменений
    GameContext::State oldState = context.get_state();
    // Собираем все события
    std::vector<std::unique_ptr<IGameEvent>> events;

    // Проверяем статические объекты (еда)
    for (auto* entity : context.get_static_objects()) {
        if (entity) {
            auto event = entity->accept(pacman);
            if (event) {
                events.push_back(std::move(event));
            }
        }
    }

    // Проверяем динамические объекты (враги)
    for (auto* entity : context.get_dynamic_objects()) {
        if (entity) {
            auto event = entity->accept(pacman);
            if (event) {
                events.push_back(std::move(event));
            }
        }
    }

    // Обрабатываем все события
    for (const auto& event : events) {
        if (event) {
            event->handle(context);
        }
    }

    // Проверяем победу (вся еда съедена)
    if (context.get_static_objects().empty() &&
        context.get_state() == GameContext::INGAME) {
        context.set_state(GameContext::WIN);
        m_endGameClock.restart(); 
    }

    // Если состояние изменилось на LOST
    if (oldState == GameContext::INGAME && context.get_state() == GameContext::LOST) {
        m_endGameClock.restart();
    }
}

void GameState::render() {
    if (!m_window.isOpen()) return;

    try {
        GameContext& context = m_context_manager.get_current_context();

        sf::Color bgColor;
        switch (context.get_state()) {
        case GameContext::INGAME:
            bgColor = sf::Color(128, 128, 128);
            break;
        case GameContext::WIN:
            bgColor = sf::Color(0, 255, 0);
            break;
        case GameContext::LOST:
            bgColor = sf::Color(255, 0, 0);
            break;
        }

        m_window.clear(bgColor);

        if (m_maze) {
            m_maze->draw_into(m_window);
        }

        Pacman* pacman = context.get_pacman();
        if (pacman) {
            pacman->draw_into(m_window);
        }

        for (auto* entity : context.get_static_objects()) {
            if (entity) entity->draw_into(m_window);
        }

        for (auto* entity : context.get_dynamic_objects()) {
            if (entity) entity->draw_into(m_window);
        }

        m_window.display();
    }
    catch (const std::exception& e) {
        std::cerr << "Error in render: " << e.what() << std::endl;
    }
}
