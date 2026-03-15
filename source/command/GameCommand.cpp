#include "command/GameCommand.hpp"

GameCommand::~GameCommand() = default;

GameCommand::GameCommand(IStateManager& state_manager,
    std::unique_ptr<GameBuilderDirector> ptr_director)
    : ChangeStateCommand(state_manager) ,m_ptr_director(std::move(ptr_director)) 
{
}

void GameCommand::execute() {
    if (m_ptr_director) {
        GameState* gameState = m_ptr_director->build(m_state_manager);
        m_state_manager.set_next_state(std::unique_ptr<IState>(gameState));
    }
}