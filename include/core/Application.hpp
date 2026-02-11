#pragma once
#include <memory>
#include <IStateManager.hpp>

class IState;

class Application: public IStateManager {
public:
	Application();
	~Application() = default;

	int run();

	void set_next_state(std::unique<IState> state) override;
private:
	std::unique_ptr<IState> m_ptr_state_next;
	std::unique_ptr<IState> m_ptr_state_current;
};