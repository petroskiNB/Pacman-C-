#include "ui/Menu.hpp"
#include "core/MyFont.hpp"
#include "core/IStateManager.hpp"
#include "command/ExitCommand.hpp"
#include <memory>

// Простая команда-заглушка для игровых кнопок
class DummyGameCommand : public ISelectCommand {
public:
    DummyGameCommand(IStateManager& /*manager*/, const std::string& /*title*/) {}
    void execute() override {
        // Пока ничего не делает
    }
};

Menu::Menu(IStateManager& state_manager) {
    float y_pos = 100;

    // Создаем команду для выхода (реальная)
    auto exit = std::make_unique<ExitCommand>(state_manager);
    ISelectCommand* cmd_exit = exit.get();
    m_commands.push_back(std::move(exit));

    // Создаем заглушки для игровых кнопок
    auto easy = std::make_unique<DummyGameCommand>(state_manager, "Easy");
    auto medium = std::make_unique<DummyGameCommand>(state_manager, "Medium");
    auto hard = std::make_unique<DummyGameCommand>(state_manager, "Hard");

    ISelectCommand* cmd_easy = easy.get();
    ISelectCommand* cmd_medium = medium.get();
    ISelectCommand* cmd_hard = hard.get();

    m_commands.push_back(std::move(easy));
    m_commands.push_back(std::move(medium));
    m_commands.push_back(std::move(hard));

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