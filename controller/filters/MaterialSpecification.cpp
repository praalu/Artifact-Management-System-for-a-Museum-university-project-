#include "MaterialSpecification.h"

MaterialSpecification::MaterialSpecification(const std::string& mat)
    : material(mat) {}

bool MaterialSpecification::isSatisfiedBy(const Artifact& a) const {
    return a.getMaterial() == material;
}
