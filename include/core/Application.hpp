#pragma once
#include <memory>
#include "IStateManager.hpp"
#include "core/IState.hpp"

class Application: public IStateManager {
public:
	Application();
	~Application() = default;

	int run();

	void set_next_state(std::unique_ptr<IState> state) override;
private:
	void apply_deferred_state_change();
private:
	std::unique_ptr<IState> m_ptr_state_next;
	std::unique_ptr<IState> m_ptr_state_current;
};