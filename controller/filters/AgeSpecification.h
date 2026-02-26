#pragma once
#include "Specification.h"

class AgeSpecification : public Specification {
private:
    int minAge;
public:
    AgeSpecification(int age);
    bool isSatisfiedBy(const Artifact& a) const override;
};
