#pragma once
#include "Command.h"
#include "../../domain/Artifact.h"
#include "../../repository/AbstractRepository.h"

class AddCommand : public Command {
private:
    AbstractRepository& repo;
    Artifact artifact;
public:
    AddCommand(AbstractRepository& r, const Artifact& a);
    void execute() override;
    void undo() override;
};
