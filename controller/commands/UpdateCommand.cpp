#include "UpdateCommand.h"

UpdateCommand::UpdateCommand(AbstractRepository& r, const Artifact& oldA, const Artifact& newA)
    : repo(r), oldArtifact(oldA), newArtifact(newA) {}

void UpdateCommand::execute() {
    repo.update(newArtifact);
}

void UpdateCommand::undo() {
    repo.update(oldArtifact);
}
