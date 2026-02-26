#pragma once
#include "AbstractRepository.h"
#include <fstream>

class CSVRepository : public AbstractRepository {
private:
    std::string filename;
    std::vector<Artifact> loadFromFile() const;
    void writeToFile(const std::vector<Artifact>& data) const;
public:
    CSVRepository(const std::string& file);
    void add(const Artifact&) override;
    void remove(const std::string&) override;
    void update(const Artifact&) override;
    Artifact findById(const std::string&) const override;
    std::vector<Artifact> getAll() const override;
};
