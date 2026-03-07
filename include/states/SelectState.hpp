#pragma once

#include "core/IState.hpp"
#include "core/IWindowKeeper.hpp"
#include "ui/Menu.hpp"

class SelectState : public IState, public IWindowKeeper {
public:
    SelectState(IStateManager& manager,
        const sf::VideoMode& mode,
        const std::string& title);

    bool do_step() override;

protected:
    void event_handling() override;
    void update() override;
    void render() override;
private:
    Menu m_menu;
};