#include "DeleteCommand.h"

DeleteCommand::DeleteCommand(AbstractRepository& r, const Artifact& a)
    : repo(r), deleted(a) {}

void DeleteCommand::execute() {
    repo.remove(deleted.getId());
}

void DeleteCommand::undo() {
    repo.add(deleted);
}
