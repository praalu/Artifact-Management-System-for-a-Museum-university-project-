#pragma once
#include "../domain/Artifact.h"
#include "../repository/AbstractRepository.h"
#include "../controller/commands/Command.h"
#include <vector>
#include <memory>
#include <stack>

class ArtifactController {
private:
    std::unique_ptr<AbstractRepository> repo;
    std::stack<std::unique_ptr<Command>> undoStack;
    std::stack<std::unique_ptr<Command>> redoStack;

public:
    ArtifactController(std::unique_ptr<AbstractRepository> repo);

    std::vector<Artifact> getAll() const;

    void addArtifact(const Artifact& a);
    void removeArtifact(const std::string& id);
    void updateArtifact(const Artifact& a);

    void undo();
    void redo();
};
