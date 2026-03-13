#include "context/GameContext.hpp"
#include <algorithm>

GameContext::GameContext(const GameContext& other)
    : m_state(other.m_state)
{
    // Копируем пакмана (если есть)
    // У Pacman пока нет clone(), но если добавим:
    // if (other.m_pacman) {
    //     m_pacman = std::make_unique<Pacman>(*other.m_pacman);
    // }
    for (const auto& obj : other.m_static_objects) {
        if (obj) {
            auto cloned = obj->clone();
            IStaticEntity* ptr = cloned.get();
            m_static_objects.push_back(std::move(cloned));
            m_static_ptrs.push_back(ptr);
        }
    }

    // Копируем динамические объекты через clone()
    for (const auto& obj : other.m_dynamic_objects) {
        if (obj) {
            auto cloned = obj->clone(); 
            IDynamicEntity* ptr = cloned.get();
            m_dynamic_objects.push_back(std::move(cloned));
            m_dynamic_ptrs.push_back(ptr);
        }
    }
}

GameContext& GameContext::operator=(const GameContext& other) {
    if (this != &other) {
        clear(); 

        m_state = other.m_state;

        // Копируем пакмана
        // if (other.m_pacman) {
        //     m_pacman = std::make_unique<Pacman>(*other.m_pacman);
        // }

        for (const auto& obj : other.m_static_objects) {
            if (obj) {
                auto cloned = obj->clone();
                IStaticEntity* ptr = cloned.get();
                m_static_objects.push_back(std::move(cloned));
                m_static_ptrs.push_back(ptr);
            }
        }

        for (const auto& obj : other.m_dynamic_objects) {
            if (obj) {
                auto cloned = obj->clone();
                IDynamicEntity* ptr = cloned.get();
                m_dynamic_objects.push_back(std::move(cloned));
                m_dynamic_ptrs.push_back(ptr);
            }
        }
    }
    return *this;
}

void GameContext::set_pacman(std::unique_ptr<Pacman> pacman) {
    m_pacman = std::move(pacman);
}

void GameContext::add_static_object(std::unique_ptr<IStaticEntity> obj) {
    IStaticEntity* ptr = obj.get();
    m_static_objects.push_back(std::move(obj));
    m_static_ptrs.push_back(ptr);
}

void GameContext::remove_static_object(IStaticEntity* obj) {
    auto it = std::find(m_static_ptrs.begin(), m_static_ptrs.end(), obj);
    if (it != m_static_ptrs.end()) {
        m_static_ptrs.erase(it);

        for (auto iter = m_static_objects.begin(); iter != m_static_objects.end(); ++iter) {
            if (iter->get() == obj) {
                m_static_objects.erase(iter);
                break;
            }
        }
    }
}

const std::vector<IStaticEntity*>& GameContext::get_static_objects() const {
    return m_static_ptrs;
}

void GameContext::add_dynamic_object(std::unique_ptr<IDynamicEntity> obj) {
    IDynamicEntity* ptr = obj.get();
    m_dynamic_objects.push_back(std::move(obj));
    m_dynamic_ptrs.push_back(ptr);
}

void GameContext::remove_dynamic_object(IDynamicEntity* obj) {
    auto it = std::find(m_dynamic_ptrs.begin(), m_dynamic_ptrs.end(), obj);
    if (it != m_dynamic_ptrs.end()) {
        m_dynamic_ptrs.erase(it);

        for (auto iter = m_dynamic_objects.begin(); iter != m_dynamic_objects.end(); ++iter) {
            if (iter->get() == obj) {
                m_dynamic_objects.erase(iter);
                break;
            }
        }
    }
}

const std::vector<IDynamicEntity*>& GameContext::get_dynamic_objects() const {
    return m_dynamic_ptrs;
}

void GameContext::clear() {
    m_pacman.reset();
    m_static_objects.clear();
    m_dynamic_objects.clear();
    m_static_ptrs.clear();
    m_dynamic_ptrs.clear();
    m_state = INGAME;
}