#include "OrSpecification.h"

OrSpecification::OrSpecification(std::shared_ptr<Specification> a, std::shared_ptr<Specification> b)
    : first(std::move(a)), second(std::move(b)) {}

bool OrSpecification::isSatisfiedBy(const Artifact& a) const {
    return first->isSatisfiedBy(a) || second->isSatisfiedBy(a);
}
