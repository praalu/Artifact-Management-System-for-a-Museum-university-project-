#include "AddCommand.h"

AddCommand::AddCommand(AbstractRepository& r, const Artifact& a)
    : repo(r), artifact(a) {}

void AddCommand::execute() {
    repo.add(artifact);
}

void AddCommand::undo() {
    repo.remove(artifact.getId());
}
