#pragma once
#include "entities/IEntity.hpp"
#include <memory>

class IStaticEntity : public IEntity {
public:
    virtual ~IStaticEntity() = default;
    virtual std::unique_ptr<IStaticEntity> clone() const = 0;
};