#pragma once
#include "core/IStateManager.hpp"
#include "command/ISelectCommand.hpp"

class ChangeStateCommand : public ISelectCommand {
public:
	ChangeStateCommand(IStateManager& state_manager);
protected:
	IStateManager& m_state_manager;
};