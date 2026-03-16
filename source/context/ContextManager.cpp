#include "context/ContextManager.hpp"
#include <iostream>
#include <stdexcept>

void ContextManager::reset(std::unique_ptr<GameContext> context, std::unique_ptr<Pacman> pacman) {
    while (!m_contexts.empty()) {
        m_contexts.pop();
    }

    m_pacman = std::move(pacman);
    m_initial_context = std::move(context);

    if (m_initial_context && m_pacman) {
        m_initial_context->set_pacman(m_pacman.get());

        auto current = std::make_unique<GameContext>();
        current->copy_from(*m_initial_context, m_pacman.get());
        m_contexts.push(std::move(current));
    }
}

GameContext& ContextManager::get_current_context() {
    if (m_contexts.empty()) {
        throw std::runtime_error("No context available");
    }
    return *m_contexts.top();
}

void ContextManager::save_current_context() {
    if (m_contexts.empty() || !m_pacman) return;

    auto new_context = std::make_unique<GameContext>();
    new_context->copy_from(*m_contexts.top(), m_pacman.get());

    m_contexts.push(std::move(new_context));

    const size_t MAX_HISTORY = 20;
    if (m_contexts.size() > MAX_HISTORY) {
        std::stack<std::unique_ptr<GameContext>> temp;
        for (size_t i = 0; i < MAX_HISTORY - 1; ++i) {
            temp.push(std::move(const_cast<std::unique_ptr<GameContext>&>(m_contexts.top())));
            m_contexts.pop();
        }
        while (!m_contexts.empty()) {
            m_contexts.pop();
        }
        while (!temp.empty()) {
            m_contexts.push(std::move(const_cast<std::unique_ptr<GameContext>&>(temp.top())));
            temp.pop();
        }
    }
}

void ContextManager::restore_previous_context() {
    if (m_contexts.empty()) return;

    if (m_contexts.size() > 1) {
        m_contexts.pop();
    }
    else {
        if (m_initial_context && m_pacman) {
            auto reset_context = std::make_unique<GameContext>();
            reset_context->copy_from(*m_initial_context, m_pacman.get());
            m_contexts.pop();
            m_contexts.push(std::move(reset_context));
        }
    }
}