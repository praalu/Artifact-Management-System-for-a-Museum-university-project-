#pragma once
#include "Specification.h"
#include <memory>

class AndSpecification : public Specification {
private:
    std::shared_ptr<Specification> first, second;
public:
    AndSpecification(std::shared_ptr<Specification> a, std::shared_ptr<Specification> b);
    bool isSatisfiedBy(const Artifact& a) const override;
};
