#pragma once

class IStateManager;

class IState {
public:
    explicit IState(IStateManager& manager)
        : m_state_manager(manager) {
    }
    virtual ~IState() = default;
    virtual bool do_step() = 0;

protected:
    IStateManager& m_state_manager;
};