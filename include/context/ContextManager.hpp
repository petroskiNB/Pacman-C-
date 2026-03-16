#pragma once
#include "context/GameContext.hpp"
#include <stack>
#include <memory>

class ContextManager {
public:
    ContextManager() = default;

    ContextManager(const ContextManager&) = delete;
    ContextManager& operator=(const ContextManager&) = delete;

    void reset(std::unique_ptr<GameContext> context, std::unique_ptr<Pacman> pacman);
    GameContext& get_current_context();
    void save_current_context();
    void restore_previous_context();

private:
    std::unique_ptr<Pacman> m_pacman;
    std::unique_ptr<GameContext> m_initial_context;
    std::stack<std::unique_ptr<GameContext>> m_contexts;
};