#pragma once
#include "Specification.h"
#include <memory>

class OrSpecification : public Specification {
private:
    std::shared_ptr<Specification> first, second;
public:
    OrSpecification(std::shared_ptr<Specification> a, std::shared_ptr<Specification> b);
    bool isSatisfiedBy(const Artifact& a) const override;
};
