#include "command/ChangeStateCommand.hpp"

ChangeStateCommand::ChangeStateCommand(IStateManager& state_manager)
    : m_state_manager(state_manager)
{
}