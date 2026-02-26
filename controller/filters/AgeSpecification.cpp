#include "AgeSpecification.h"

AgeSpecification::AgeSpecification(int age)
    : minAge(age) {}

bool AgeSpecification::isSatisfiedBy(const Artifact& a) const {
    return a.getAge() >= minAge;
}
