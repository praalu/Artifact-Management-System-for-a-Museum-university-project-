#pragma once
#include "AbstractRepository.h"
#include <QString>

class JSONRepository : public AbstractRepository {
private:
    QString filename;
    std::vector<Artifact> loadFromFile() const;
    void writeToFile(const std::vector<Artifact>& data) const;
public:
    JSONRepository(const QString& file);
    void add(const Artifact&) override;
    void remove(const std::string&) override;
    void update(const Artifact&) override;
    Artifact findById(const std::string&) const override;
    std::vector<Artifact> getAll() const override;
};
