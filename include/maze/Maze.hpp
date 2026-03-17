#pragma once
#include "ui/IDrawable.hpp"
#include <vector>
#include <memory>

class Room;

class Maze : public IDrawable {
public:
    explicit Maze(std::vector<std::unique_ptr<Room>> rooms);
    ~Maze() = default;

    void draw_into(sf::RenderWindow& window) const override; 

    void prepare_for_drawing();

    const std::vector<Room*>& get_rooms() const;

    Maze(const Maze&) = delete;
    Maze& operator=(const Maze&) = delete;

private:
    float m_offsetX;  
    float m_offsetY;
    std::vector<std::unique_ptr<Room>> m_rooms;  
    std::vector<Room*> m_room_ptrs;               
};
