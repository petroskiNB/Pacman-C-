#include "ui/Button.hpp"
#include "core/MyFont.hpp"

void Button::set(
    sf::Vector2f pos,
    sf::Vector2f size,
    const std::string& text,
    std::size_t font_size,
    ISelectCommand* command
) {
    m_rectangle.setPosition(pos);
    m_rectangle.setSize(size);
    m_rectangle.setFillColor(sf::Color(200, 160, 180));
    m_rectangle.setOutlineColor(sf::Color::Blue);
    m_rectangle.setOutlineThickness(3);

    m_text.setFont(MyFont::Instance());
    m_text.setString(text);
    m_text.setCharacterSize(font_size);
    m_text.setFillColor(sf::Color::Black);

    sf::FloatRect textBounds = m_text.getLocalBounds();
    m_text.setPosition(sf::Vector2f{
        pos.x + (size.x - textBounds.size.x) / 2,
        pos.y + (size.y - textBounds.size.y) / 2 - textBounds.position.y
        });

    m_ptr_command = command;
}

void Button::select() {
    m_rectangle.setOutlineColor(sf::Color::Yellow);
}

void Button::unselect() {
    m_rectangle.setOutlineColor(sf::Color::Blue);
}

bool Button::is_position_in(sf::Vector2f pos) const {
    return m_rectangle.getGlobalBounds().contains(pos);
}

void Button::push() {
    if (m_ptr_command)
        m_ptr_command->execute();
}

void Button::draw_into(sf::RenderWindow& window) const {
    window.draw(m_rectangle);
    window.draw(m_text);
}