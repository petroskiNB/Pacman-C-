#include "ui/Menu.hpp"
#include "core/MyFont.hpp"
#include "core/IStateManager.hpp"
#include "command/ExitCommand.hpp"
#include <memory>

// Временная команда для GameState (пока без GameState)
class SimpleGameCommand : public ISelectCommand {
public:
    SimpleGameCommand(IStateManager& manager, const std::string& /*title*/)
        : m_manager(manager) {
    }

    void execute() override {
        // Пока ничего не делает
    }

private:
    IStateManager& m_manager;
};

Menu::Menu(IStateManager& state_manager) {
    // Создаем команды
    auto game_easy = std::make_unique<SimpleGameCommand>(state_manager, "Easy");
    auto game_medium = std::make_unique<SimpleGameCommand>(state_manager, "Medium");
    auto game_hard = std::make_unique<SimpleGameCommand>(state_manager, "Hard");
    auto exit = std::make_unique<ExitCommand>(state_manager);

    // Сохраняем сырые указатели
    ISelectCommand* cmd_easy = game_easy.get();
    ISelectCommand* cmd_medium = game_medium.get();
    ISelectCommand* cmd_hard = game_hard.get();
    ISelectCommand* cmd_exit = exit.get();

    // Сохраняем команды
    m_commands.push_back(std::move(game_easy));
    m_commands.push_back(std::move(game_medium));
    m_commands.push_back(std::move(game_hard));
    m_commands.push_back(std::move(exit));

    float y_pos = 100;

    // Создаем кнопки через emplace_back и сразу настраиваем
    m_buttons.emplace_back();
    m_buttons.back().set(
        sf::Vector2f{ 75, y_pos },
        sf::Vector2f{ 250, 100 },
        "Easy",
        40,
        cmd_easy
    );

    m_buttons.emplace_back();
    m_buttons.back().set(
        sf::Vector2f{ 75, y_pos + 120 },
        sf::Vector2f{ 250, 100 },
        "Medium",
        40,
        cmd_medium
    );

    m_buttons.emplace_back();
    m_buttons.back().set(
        sf::Vector2f{ 75, y_pos + 240 },
        sf::Vector2f{ 250, 100 },
        "Hard",
        40,
        cmd_hard
    );

    m_buttons.emplace_back();
    m_buttons.back().set(
        sf::Vector2f{ 75, y_pos + 360 },
        sf::Vector2f{ 250, 100 },
        "Exit",
        40,
        cmd_exit
    );
}

void Menu::process_mouse(sf::Vector2f pos, bool is_pressed) {
    for (Button& button : m_buttons) {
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
    for (const Button& button : m_buttons) {
        button.draw_into(window);
    }
}