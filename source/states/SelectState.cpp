#include "states/SelectState.hpp"
#include <SFML/Window/Event.hpp>
#include "core/MyFont.hpp"

SelectState::SelectState(IStateManager& manager,
    const sf::VideoMode& mode,
    const std::string& title)
    : IState(manager),
    IWindowKeeper(mode, title),
    m_menu(manager)
{
    MyFont::Instance(); 
}

bool SelectState::do_step() {
    event_handling();
    update();
    render();

    return m_window.isOpen();
}

void SelectState::event_handling() {
    while (auto event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        else if (auto* mouse_moved = event->getIf<sf::Event::MouseMoved>()) {
            // В SFML 3.0 position это sf::Vector2i
            sf::Vector2f world_pos = m_window.mapPixelToCoords(
                sf::Vector2i{ mouse_moved->position.x, mouse_moved->position.y }
            );
            m_menu.process_mouse(world_pos, false);
        }
        else if (auto* mouse_pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse_pressed->button == sf::Mouse::Button::Left) {
                sf::Vector2f world_pos = m_window.mapPixelToCoords(
                    sf::Vector2i{ mouse_pressed->position.x, mouse_pressed->position.y }
                );
                m_menu.process_mouse(world_pos, true);
            }
        }
    }
}

void SelectState::update() {
    // Пусто
}

void SelectState::render() {
    m_window.clear(sf::Color(230, 230, 230)); // светло-серый
    m_menu.draw_into(m_window);
    m_window.display();
}