#pragma once
#include "entities/IPreparable.hpp"
#include "maze/Room.hpp"

class IEntity;
class Room;

class IRoomSide : public IPreparable {
public:
    virtual ~IRoomSide() = default;

    virtual void enter(IEntity* entity) = 0;
    virtual Room::Direction get_direction() const = 0;
};