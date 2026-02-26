#pragma once
#include "../domain/Artifact.h"
#include <vector>
#include <stdexcept>

class AbstractRepository {
public:
    virtual void add(const Artifact&) = 0;
    virtual void remove(const std::string&) = 0;
    virtual void update(const Artifact&) = 0;
    virtual Artifact findById(const std::string&) const = 0;
    virtual std::vector<Artifact> getAll() const = 0;
    virtual ~AbstractRepository() = default;
};
