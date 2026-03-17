#pragma once
#include "builder/IGameBuilder.hpp"
#include "states/GameState.hpp"
#include <vector>
#include "maze/Room.hpp"
#include "context/GameContext.hpp"

class CommonBuilder : public IGameBuilder{
protected:
	float m_offsetX;
	float m_offsetY;
	float m_width;
	float m_height;
	float m_room_size;
	std::vector<std::vector<Room*>> m_rooms;
	GameContext m_context;
	GameState* m_game_state;
	std::unique_ptr<Pacman> m_pacman;

public:
	CommonBuilder(float width, float height, float room_size, float offsetX = 0, float offsetY = 0);
	virtual ~CommonBuilder() = default;

	void create_context(float dynamic_objects_ratio) override;
	void create_state(IStateManager& state_manager, sf::VideoMode mode, std::string window_title) override;
	void set_all_to_state() override;
	GameState* get_game() override;

	virtual void create_rooms() override = 0;
	virtual void set_room_sides() override = 0;
};