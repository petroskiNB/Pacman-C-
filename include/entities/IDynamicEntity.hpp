#pragma once
#include "entities/IEntity.hpp"
#include "events/IVisitable.hpp"
#include <memory>

class IDynamicEntity : public IEntity , public IVisitable {
public:
    virtual ~IDynamicEntity() = default;
    virtual std::unique_ptr<IDynamicEntity> clone() const = 0;
    virtual void action() = 0;
};