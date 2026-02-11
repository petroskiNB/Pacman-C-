#pragma once

class IStateManager;

class IState {
public:
	explicit IState(IStateManager& manager);
	virtual ~IState() = default;
	virtual bool do_step() = 0;

protected: 
	IState& m_state_manager;
};