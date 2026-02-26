#pragma once
#include "Command.h"
#include "../../domain/Artifact.h"
#include "../../repository/AbstractRepository.h"

class UpdateCommand : public Command {
private:
    AbstractRepository& repo;
    Artifact oldArtifact, newArtifact;
public:
    UpdateCommand(AbstractRepository& r, const Artifact& oldA, const Artifact& newA);
    void execute() override;
    void undo() override;
};
