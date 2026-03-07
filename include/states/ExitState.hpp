#pragma once

#include "core/IState.hpp"

class ExitState : public IState {
public:
    using IState::IState;

    bool do_step() override;
};