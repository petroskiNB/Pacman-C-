#pragma once
#include "command/ChangeStateCommand.hpp"

class ExitCommand : public ChangeStateCommand {
public:
    ExitCommand(IStateManager& state_manager);
    void execute() override;
};