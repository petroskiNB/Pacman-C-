#pragma once
#include <memory>

class IVisitor;
class IGameEvent;

class IVisitable {
public:
    virtual ~IVisitable() = default;
    virtual std::unique_ptr<IGameEvent> accept(IVisitor* ptr_visitor) = 0;
};