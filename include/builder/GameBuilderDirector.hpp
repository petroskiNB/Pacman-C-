#pragma once
#include "builder/IGameBuilder.hpp"
#include "states/GameState.hpp"

class GameBuilderDirector {
public:
	GameBuilderDirector(IGameBuilder* ptr_builder, sf::VideoMode mode, std::string window_title, float dynamic_object_ratio);
	GameState* build(IStateManager& state_manager);
private:
	IGameBuilder* m_ptr_builder;
	std::string m_window_title;
	sf::VideoMode m_mode;
	float m_dynamic_object_ratio;
};