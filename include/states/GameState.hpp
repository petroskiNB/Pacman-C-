#pragma once
#include "maze/Maze.hpp"
#include "core/IState.hpp"
#include "core/IWindowKeeper.hpp"
#include "context/ContextManager.hpp"
#include "events/IGameEvent.hpp"

class GameState : public IState, public IWindowKeeper {
public:
    GameState(IStateManager& manager, const sf::VideoMode& mode, const std::string& title);
    void set_maze(std::unique_ptr<Maze>&& maze);
    void set_context(std::unique_ptr<GameContext>&& context, std::unique_ptr<Pacman>&& pacman);
    bool do_step() override;
private:
    sf::Clock m_moveClock;
    const float MOVE_DELAY = 0.15f;

    void event_handling() override;
    void update() override;
    void render() override;

    void process_key_pressed(const sf::Event::KeyPressed& key_event);
    void process_entities_interactions();  

    std::unique_ptr<Maze> m_maze;
    ContextManager m_context_manager;
};