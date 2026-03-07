#pragma once
#include "command/ISelectCommand.hpp"
#include "core/IStateManager.hpp"

class ExitCommand : public ISelectCommand {
public:
    explicit ExitCommand(IStateManager& manager);
    void execute() override;

private:
    IStateManager& m_state_manager;
};