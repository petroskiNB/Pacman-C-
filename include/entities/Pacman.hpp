#pragma once
#include "entities/IEntity.hpp"
#include <SFML/Graphics.hpp>
#include "events/IVisitor.hpp"
#include "maze/Room.hpp"

class Food;
class Enemy;
class IGameEvent;

class Pacman : public IEntity, public IVisitor {
public:
    Pacman() = default;
    Pacman(const Pacman& other) = default;

    // IEntity
    void set_location(Room* ptr_room) override;
    Room* get_location() const override;

    // IPreparable
    void prepare_for_drawing() override;

    // IDrawable
    void draw_into(sf::RenderWindow& window) const override;
    void move(Room::Direction direction);


    std::unique_ptr<IGameEvent> visit(Food* ptr_food) override;
    std::unique_ptr<IGameEvent> visit(Enemy* ptr_enemy) override;
private:
    static constexpr float MOVE_DELAY = 0.15f;
    sf::Clock m_moveClock;
    Room* m_ptr_room = nullptr;  
    sf::CircleShape m_shape;      
};