#pragma once
#include "entities/IStaticEntity.hpp"
#include <SFML/Graphics.hpp>

class IVisitor;
class IGameEvent;

class Food : public IStaticEntity {
public:
    Food() = default;
    Food(const Food& other) = default; 

    void set_location(Room* ptr_room) override;
    Room* get_location() const override;

    // IPreparable
    void prepare_for_drawing() override;

    // IDrawable
    void draw_into(sf::RenderWindow& window) const override;

    // IStaticEntity 
    std::unique_ptr<IStaticEntity> clone() const override;

    std::unique_ptr<IGameEvent> accept(IVisitor* ptr_visitor) override;
private:
    Room* m_ptr_room = nullptr;
    sf::CircleShape m_shape;
};