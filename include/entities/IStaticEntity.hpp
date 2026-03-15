#pragma once
#include "entities/IEntity.hpp"
#include "events/IVisitable.hpp"
#include <memory>

class IStaticEntity : public IEntity, public IVisitable {
public:
    virtual ~IStaticEntity() = default;
    virtual std::unique_ptr<IStaticEntity> clone() const = 0;
};