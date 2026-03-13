#pragma once
#include "entities/IEntity.hpp"
#include <SFML/Graphics.hpp>

class Pacman : public IEntity {
public:
    Pacman() = default;

    // Конструктор копирования
    Pacman(const Pacman& other) = default;

    // IEntity
    void set_location(Room* ptr_room) override;
    Room* get_location() const override;

    // IPreparable
    void prepare_for_drawing() override;

    // IDrawable
    void draw_into(sf::RenderWindow& window) const override;

    void move(Room::Direction direction);
private:
    Room* m_ptr_room = nullptr;  
    sf::CircleShape m_shape;      
};