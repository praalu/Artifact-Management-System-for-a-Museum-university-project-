#include "../domain/Artifact.h"
#include "../repository/CSVRepository.h"
#include "../controller/ArtifactController.h"
#include <cassert>
#include <fstream>
#include <iostream>

void testArtifactController() {
    std::ofstream ofs("test_artifacts.csv");
    ofs << ""; ofs.close();

    auto repo = std::make_unique<CSVRepository>("test_artifacts.csv");
    ArtifactController controller(std::move(repo));

    Artifact a1("A01", "Vase", "Egypt", 3000, "Clay");
    Artifact a2("A02", "Sword", "Japan", 500, "Steel");

    controller.addArtifact(a1);
    controller.addArtifact(a2);
    assert(controller.getAll().size() == 2);

    controller.removeArtifact("A01");
    assert(controller.getAll().size() == 1);
    assert(controller.getAll()[0].getId() == "A02");

    controller.undo();
    assert(controller.getAll().size() == 2);

    controller.redo();
    assert(controller.getAll().size() == 1);

    std::cout << "All ArtifactController tests passed.\n";
}

int main() {
    testArtifactController();
    return 0;
}