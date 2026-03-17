#include "ui/Menu.hpp"
#include "core/MyFont.hpp"
#include "core/IStateManager.hpp"
#include "command/ExitCommand.hpp"
#include "command/GameCommand.hpp"
#include "builder/SimpleBuilder.hpp"
#include "builder/ComplexBuilder.hpp"
#include "builder/GameBuilderDirector.hpp"
#include <memory>

Menu::Menu(IStateManager& state_manager) {
    float y_pos = 100;
    sf::VideoMode gameMode({ 1080, 720 });

    // Размеры лабиринта
    float labyrinthWidth = 800.0f;
    float labyrinthHeight = 600.0f;
    float roomSize = 50.0f;
    float offsetX = (static_cast<float>(gameMode.size.x) - labyrinthWidth) / 2.0f;
    float offsetY = (static_cast<float>(gameMode.size.y) - labyrinthHeight) / 2.0f;

    // Создаем команду для выхода
    auto exit = std::make_unique<ExitCommand>(state_manager);
    ISelectCommand* cmd_exit = exit.get();
    m_commands.push_back(std::move(exit));

    // EASY: SimpleBuilder + 0.0 врагов
    auto easy_builder = std::make_unique<SimpleBuilder>(labyrinthWidth,
        labyrinthHeight,
        roomSize,
        offsetX,  // ПЕРЕДАЕМ СМЕЩЕНИЕ
        offsetY);
    IGameBuilder* easy_builder_ptr = easy_builder.get();
    m_builders.push_back(std::move(easy_builder));  // СОХРАНЯЕМ билдер!

    auto easy_director = std::make_unique<GameBuilderDirector>(
        easy_builder_ptr,  // теперь указатель валиден все время жизни Menu
        sf::VideoMode({ 1080, 720 }),
        "Level: Easy",
        0.0f
    );
    auto easy_cmd = std::make_unique<GameCommand>(state_manager, std::move(easy_director));
    ISelectCommand* cmd_easy = easy_cmd.get();
    m_commands.push_back(std::move(easy_cmd));

    // MEDIUM: SimpleBuilder + 0.03 врагов
    auto medium_builder = std::make_unique<SimpleBuilder>(labyrinthWidth,
        labyrinthHeight,
        roomSize,
        offsetX,  // ПЕРЕДАЕМ СМЕЩЕНИЕ
        offsetY);
    IGameBuilder* medium_builder_ptr = medium_builder.get();
    m_builders.push_back(std::move(medium_builder));  // СОХРАНЯЕМ билдер!

    auto medium_director = std::make_unique<GameBuilderDirector>(
        medium_builder_ptr,
        sf::VideoMode({ 1080, 720 }),
        "Level: Medium",
        0.03f
    );
    auto medium_cmd = std::make_unique<GameCommand>(state_manager, std::move(medium_director));
    ISelectCommand* cmd_medium = medium_cmd.get();
    m_commands.push_back(std::move(medium_cmd));

    // HARD: ComplexBuilder + 0.07 врагов
    auto hard_builder = std::make_unique<ComplexBuilder>(labyrinthWidth,
        labyrinthHeight,
        roomSize,
        offsetX,  // ПЕРЕДАЕМ СМЕЩЕНИЕ
        offsetY);
    IGameBuilder* hard_builder_ptr = hard_builder.get();
    m_builders.push_back(std::move(hard_builder));  // СОХРАНЯЕМ билдер!

    auto hard_director = std::make_unique<GameBuilderDirector>(
        hard_builder_ptr,
        sf::VideoMode({ 1080, 720 }),
        "Level: Hard",
        0.07f
    );
    auto hard_cmd = std::make_unique<GameCommand>(state_manager, std::move(hard_director));
    ISelectCommand* cmd_hard = hard_cmd.get();
    m_commands.push_back(std::move(hard_cmd));

    // Создаем кнопки
    Button btn1;
    btn1.set(sf::Vector2f{ 75, y_pos }, sf::Vector2f{ 250, 100 }, "Easy", 40, cmd_easy);
    m_buttons.push_back(std::move(btn1));

    Button btn2;
    btn2.set(sf::Vector2f{ 75, y_pos + 120 }, sf::Vector2f{ 250, 100 }, "Medium", 40, cmd_medium);
    m_buttons.push_back(std::move(btn2));

    Button btn3;
    btn3.set(sf::Vector2f{ 75, y_pos + 240 }, sf::Vector2f{ 250, 100 }, "Hard", 40, cmd_hard);
    m_buttons.push_back(std::move(btn3));

    Button btn4;
    btn4.set(sf::Vector2f{ 75, y_pos + 360 }, sf::Vector2f{ 250, 100 }, "Exit", 40, cmd_exit);
    m_buttons.push_back(std::move(btn4));
}

void Menu::process_mouse(sf::Vector2f pos, bool is_pressed) {
    for (auto& button : m_buttons) {
        if (button.is_position_in(pos)) {
            button.select();
            if (is_pressed) {
                button.push();
            }
        }
        else {
            button.unselect();
        }
    }
}

void Menu::draw_into(sf::RenderWindow& window) const {
    for (const auto& button : m_buttons) {
        button.draw_into(window);
    }
}