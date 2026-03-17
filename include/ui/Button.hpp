#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <ui/IDrawable.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <command/ISelectCommand.hpp>
#include <core/MyFont.hpp>  

class Button : public IDrawable {
public:
	Button()
		: m_text(MyFont::Instance()) 
	{
	}

	Button(
		sf::Vector2f pos,
		sf::Vector2f size,
		const std::string& text,
		std::size_t font_size,
		ISelectCommand* command
	) : Button()  
	{
		set(pos, size, text, font_size, command);
	}

	void set(
		sf::Vector2f pos,
		sf::Vector2f size,
		const std::string& text,
		std::size_t font_size,
		ISelectCommand* command
	);

	void select();
	void unselect();
	bool is_position_in(sf::Vector2f pos) const;
	void push();
	void draw_into(sf::RenderWindow& window) const override;

private:
	sf::Text m_text;           
	sf::RectangleShape m_rectangle;
	ISelectCommand* m_ptr_command = nullptr;
};
