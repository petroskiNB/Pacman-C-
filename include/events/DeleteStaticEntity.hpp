#pragma once
#include "events/IGameEvent.hpp"
#include "entities/IStaticEntity.hpp"
#include "context/GameContext.hpp"

class DeleteStaticEntity : public IGameEvent {
public:
    explicit DeleteStaticEntity(IStaticEntity* ptr_entity);
    void handle(GameContext& context) const override;

private:
    IStaticEntity* m_ptr_entity;
};