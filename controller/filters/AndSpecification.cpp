#include "AndSpecification.h"

AndSpecification::AndSpecification(std::shared_ptr<Specification> a, std::shared_ptr<Specification> b)
    : first(std::move(a)), second(std::move(b)) {}

bool AndSpecification::isSatisfiedBy(const Artifact& a) const {
    return first->isSatisfiedBy(a) && second->isSatisfiedBy(a);
}
