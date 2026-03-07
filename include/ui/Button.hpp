#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <ui/IDrawable.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <command/ISelectCommand.hpp>
#include <core/MyFont.hpp>  // Добавляем для доступа к шрифту

class Button : public IDrawable {
public:
	// Конструктор по умолчанию - инициализируем Text шрифтом из MyFont
	Button()
		: m_text(MyFont::Instance())  // важно! передаем шрифт
	{
	}

	Button(
		sf::Vector2f pos,
		sf::Vector2f size,
		const std::string& text,
		std::size_t font_size,
		ISelectCommand* command
	) : Button()  // вызываем конструктор по умолчанию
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
	sf::Text m_text;           // теперь инициализирован в конструкторе
	sf::RectangleShape m_rectangle;
	ISelectCommand* m_ptr_command = nullptr;
};
