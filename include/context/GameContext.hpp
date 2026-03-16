#pragma once
#include <vector>
#include <memory>
#include "entities/Pacman.hpp"
#include "entities/IStaticEntity.hpp"
#include "entities/IDynamicEntity.hpp"

class GameContext {
public:
    enum State { INGAME, WIN, LOST };

    GameContext() = default;
    GameContext(const GameContext& other);
    GameContext& operator=(const GameContext& other);
    ~GameContext() = default;

    Pacman* get_pacman() const { return m_pacman; }
    void set_pacman(Pacman* pacman);

    State get_state() const { return m_state; }
    void set_state(State state) { m_state = state; }

    void add_static_object(std::unique_ptr<IStaticEntity> obj);
    void remove_static_object(IStaticEntity* obj);
    const std::vector<IStaticEntity*>& get_static_objects() const;

    void add_dynamic_object(std::unique_ptr<IDynamicEntity> obj);
    void remove_dynamic_object(IDynamicEntity* obj);
    const std::vector<IDynamicEntity*>& get_dynamic_objects() const;

    void clear();
    void copy_from(const GameContext& other, Pacman* pacman);

private:
    Pacman* m_pacman = nullptr;
    std::vector<std::unique_ptr<IStaticEntity>> m_static_objects;
    std::vector<std::unique_ptr<IDynamicEntity>> m_dynamic_objects;
    std::vector<IStaticEntity*> m_static_ptrs;
    std::vector<IDynamicEntity*> m_dynamic_ptrs;
    State m_state = INGAME;
};