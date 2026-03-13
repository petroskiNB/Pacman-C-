#pragma once
#include "entities/IDynamicEntity.hpp"

class Enemy : public IDynamicEntity {
public:
    Enemy() = default;
    Enemy(const Enemy& other) = default;  

    void set_location(Room* ptr_room) override;
    Room* get_location() const override;

    // IPreparable
    void prepare_for_drawing() override;

    // IDrawable
    void draw_into(sf::RenderWindow& window) const override;

    // IDynamicEntity
    std::unique_ptr<IDynamicEntity> clone() const override;
    void action() override;

private:
    Room* m_ptr_room = nullptr;
    sf::CircleShape m_shape;
    sf::Clock m_stopwatch;
};