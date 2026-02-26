#include <QApplication>
#include "ui/MainWindow.h"
#include "controller/ArtifactController.h"
#include "repository/CSVRepository.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    auto repo = std::make_unique<CSVRepository>("artifacts.csv");
    auto controller = std::make_unique<ArtifactController>(std::move(repo));

    MainWindow window(controller.get());
    window.show();

    return app.exec();
}
