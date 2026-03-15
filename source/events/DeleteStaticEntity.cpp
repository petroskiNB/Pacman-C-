#include "events/DeleteStaticEntity.hpp"
#include "context/GameContext.hpp"

DeleteStaticEntity::DeleteStaticEntity(IStaticEntity* ptr_entity)
    : m_ptr_entity(ptr_entity)
{
}

void DeleteStaticEntity::handle(GameContext& context) const{
    if (m_ptr_entity) {
        context.remove_static_object(m_ptr_entity);
    }
}

