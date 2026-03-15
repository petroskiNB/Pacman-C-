#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include "ui/Button.hpp"
#include "ui/IDrawable.hpp"
#include "builder/IGameBuilder.hpp" 

class IStateManager;

class Menu : public IDrawable {
public:
	Menu(IStateManager& state_manager);
	void process_mouse(sf::Vector2f pos, bool is_pressed);
	void draw_into(sf::RenderWindow& window) const override;
private:
	std::vector<std::unique_ptr<ISelectCommand>> m_commands;
	std::vector<Button> m_buttons;
	std::vector<std::unique_ptr<IGameBuilder>> m_builders;
};