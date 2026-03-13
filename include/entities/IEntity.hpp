#pragma once
#include "entities/IPreparable.hpp"

class Room;

class IEntity : public IPreparable {
public:
    virtual ~IEntity() = default;

    virtual void set_location(Room* ptr_room) = 0;
    virtual Room* get_location() const = 0;

protected:
    Room* m_ptr_room = nullptr;
};