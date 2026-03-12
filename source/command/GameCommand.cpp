#include "command/GameCommand.hpp"

GameCommand::~GameCommand() = default;

GameCommand::GameCommand(IStateManager& state_manager,
    std::unique_ptr<GameBuilderDirector> ptr_director)
    : ChangeStateCommand(state_manager) ,m_ptr_director(std::move(ptr_director))  // инициализируем m_ptr_director
{
}

void GameCommand::execute() {
    // Пока заглушка
    // Потом здесь будем использовать m_ptr_director->createGameState()
}