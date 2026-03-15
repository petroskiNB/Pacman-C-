#pragma once
#include "events/IGameEvent.hpp"
#include "context/GameContext.hpp"

class LostGame :public IGameEvent {
public:
	void handle(GameContext& context) const override;
};