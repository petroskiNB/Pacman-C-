#pragma once
#include <memory>

class GameContext;

class IGameEvent {
public:
    virtual ~IGameEvent() = default;
    virtual void handle(GameContext& context) const = 0;
};