#pragma once
#include "Specification.h"
#include <string>

class MaterialSpecification : public Specification {
private:
    std::string material;
public:
    MaterialSpecification(const std::string& mat);
    bool isSatisfiedBy(const Artifact& a) const override;
};
