#include "states/GameState.hpp"

GameState::GameState(IStateManager& manager,
    const sf::VideoMode& mode,
    const std::string& title)
    : IState(manager),
    IWindowKeeper(mode, title)
{
}

bool GameState::do_step()
{
    event_handling();
    update();
    render();

    return true;
}