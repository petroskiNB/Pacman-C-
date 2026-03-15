#pragma once
#include "command/ChangeStateCommand.hpp"
#include "builder/GameBuilderDirector.hpp"

class GameBuilderDirector;

class GameCommand : public ChangeStateCommand{
public:
	GameCommand(IStateManager& state_manager, std::unique_ptr<GameBuilderDirector> director);
	void execute() override;
	~GameCommand();
private:
	std::unique_ptr<GameBuilderDirector> m_ptr_director;
};