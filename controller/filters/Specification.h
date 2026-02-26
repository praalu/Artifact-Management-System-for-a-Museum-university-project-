#pragma once
#include "../../domain/Artifact.h"

class Specification {
public:
    virtual bool isSatisfiedBy(const Artifact& a) const = 0;
    virtual ~Specification() = default;
};
