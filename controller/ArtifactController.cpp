#include "ArtifactController.h"
#include "commands/AddCommand.h"
#include "commands/DeleteCommand.h"
#include "commands/UpdateCommand.h"

ArtifactController::ArtifactController(std::unique_ptr<AbstractRepository> repo)
    : repo(std::move(repo)) {}

std::vector<Artifact> ArtifactController::getAll() const {
    return repo->getAll();
}

void ArtifactController::addArtifact(const Artifact& a) {
    auto cmd = std::make_unique<AddCommand>(*repo, a);
    cmd->execute();
    undoStack.push(std::move(cmd));
    while (!redoStack.empty()) redoStack.pop();
}

void ArtifactController::removeArtifact(const std::string& id) {
    Artifact old = repo->findById(id);
    auto cmd = std::make_unique<DeleteCommand>(*repo, old);
    cmd->execute();
    undoStack.push(std::move(cmd));
    while (!redoStack.empty()) redoStack.pop();
}

void ArtifactController::updateArtifact(const Artifact& a) {
    Artifact old = repo->findById(a.getId());
    auto cmd = std::make_unique<UpdateCommand>(*repo, old, a);
    cmd->execute();
    undoStack.push(std::move(cmd));
    while (!redoStack.empty()) redoStack.pop();
}

void ArtifactController::undo() {
    if (!undoStack.empty()) {
        auto cmd = std::move(undoStack.top());
        undoStack.pop();
        cmd->undo();
        redoStack.push(std::move(cmd));
    }
}

void ArtifactController::redo() {
    if (!redoStack.empty()) {
        auto cmd = std::move(redoStack.top());
        redoStack.pop();
        cmd->execute();
        undoStack.push(std::move(cmd));
    }
}
