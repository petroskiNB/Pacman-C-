#pragma once
#include "ui/IDrawable.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <memory>

class IRoomSide;
class IEntity;

class Room : public IDrawable {
public:
    enum Direction { INVALID = -1, LEFT, RIGHT, UP, DOWN };

    explicit Room(float size);
    ~Room();
    void draw_into(sf::RenderWindow& window) const override;

    float get_size() const;
    sf::Vector2f get_position() const;
    void set_position(sf::Vector2f pos);

    void set_side(Direction dir, IRoomSide* ptr_side);
    IRoomSide* get_side(Direction dir) const;

    Direction get_direction(IRoomSide* ptr_side) const;  

    void add_entity(IEntity* entity);
    void remove_entity(IEntity* entity);
    const std::vector<IEntity*>& get_entities() const;

private:
    sf::RectangleShape m_rectangle;
    std::array<IRoomSide*, 4> m_sides;  
    std::vector<IEntity*> m_entities;   
    float m_size;                     
    sf::Vector2f m_position;              
};