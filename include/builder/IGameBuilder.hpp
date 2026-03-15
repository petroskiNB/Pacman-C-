#pragma once
#include "states/GameState.hpp"

class IGameBuilder {
public:
	virtual ~IGameBuilder() = default;

	virtual void create_rooms() = 0;
	virtual void set_room_sides() = 0;
	virtual void create_context(float dynamic_objects_ratio) = 0;
	virtual void create_state(IStateManager& state_manager, sf::VideoMode mode, std::string window_title) = 0;
	virtual void set_all_to_state() = 0;
	virtual GameState* get_game() = 0;
};