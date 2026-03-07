#include "command/ExitCommand.hpp"
#include "states/ExitState.hpp"
#include <memory>

ExitCommand::ExitCommand(IStateManager& manager)
    : m_state_manager(manager) {
}

void ExitCommand::execute() {
    m_state_manager.set_next_state(std::make_unique<ExitState>(m_state_manager));
}