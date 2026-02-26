#pragma once
#include "Command.h"
#include "../../domain/Artifact.h"
#include "../../repository/AbstractRepository.h"

class DeleteCommand : public Command {
private:
    AbstractRepository& repo;
    Artifact deleted;
public:
    DeleteCommand(AbstractRepository& r, const Artifact& a);
    void execute() override;
    void undo() override;
};
