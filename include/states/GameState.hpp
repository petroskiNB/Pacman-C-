#pragma once

#include "core/IState.hpp"
#include "core/IWindowKeeper.hpp"

class GameState : public IState, public IWindowKeeper {
public:
    GameState(IStateManager& manager, const sf::VideoMode& mode, const std::string& title);

    bool do_step() override;
};