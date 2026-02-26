#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QShortcut>
#include "../controller/filters/MaterialSpecification.h"
#include "../controller/filters/AgeSpecification.h"
#include "../controller/filters/AndSpecification.h"
#include "../controller/filters/OrSpecification.h"

MainWindow::MainWindow(ArtifactController* ctrl, QWidget* parent)
    : QMainWindow(parent), controller(ctrl) {
    setupUI();
    refreshList(controller->getAll());

    new QShortcut(QKeySequence("Ctrl+Z"), this, SLOT(onUndo()));
    new QShortcut(QKeySequence("Ctrl+X"), this, SLOT(onRedo()));
}

void MainWindow::setupUI() {
    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);
    listWidget = new QListWidget();

    QFormLayout* form = new QFormLayout();
    idInput = new QLineEdit();
    nameInput = new QLineEdit();
    originInput = new QLineEdit();
    ageInput = new QLineEdit();
    materialInput = new QLineEdit();

    form->addRow("ID", idInput);
    form->addRow("Name", nameInput);
    form->addRow("Origin", originInput);
    form->addRow("Age", ageInput);
    form->addRow("Material", materialInput);

    QHBoxLayout* buttons = new QHBoxLayout();
    addButton = new QPushButton("Add");
    updateButton = new QPushButton("Update");
    removeButton = new QPushButton("Remove");
    filterButton = new QPushButton("Filter");
    undoButton = new QPushButton("Undo");
    redoButton = new QPushButton("Redo");

    buttons->addWidget(addButton);
    buttons->addWidget(updateButton);
    buttons->addWidget(removeButton);
    buttons->addWidget(filterButton);
    buttons->addWidget(undoButton);
    buttons->addWidget(redoButton);

    layout->addWidget(listWidget);
    layout->addLayout(form);
    layout->addLayout(buttons);

    setCentralWidget(central);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::onUpdate);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::onRemove);
    connect(filterButton, &QPushButton::clicked, this, &MainWindow::onFilter);
    connect(undoButton, &QPushButton::clicked, this, &MainWindow::onUndo);
    connect(redoButton, &QPushButton::clicked, this, &MainWindow::onRedo);
}

void MainWindow::refreshList(const std::vector<Artifact>& artifacts) {
    listWidget->clear();
    for (const auto& a : artifacts) {
        listWidget->addItem(QString::fromStdString(
            a.getId() + ": " + a.getName() + ", " + a.getOrigin() + 
            ", Age: " + std::to_string(a.getAge()) + ", " + a.getMaterial()));
    }
}

void MainWindow::onAdd() {
    Artifact a(
        idInput->text().toStdString(),
        nameInput->text().toStdString(),
        originInput->text().toStdString(),
        ageInput->text().toInt(),
        materialInput->text().toStdString()
    );
    controller->addArtifact(a);
    refreshList(controller->getAll());
}

void MainWindow::onUpdate() {
    Artifact a(
        idInput->text().toStdString(),
        nameInput->text().toStdString(),
        originInput->text().toStdString(),
        ageInput->text().toInt(),
        materialInput->text().toStdString()
    );
    controller->updateArtifact(a);
    refreshList(controller->getAll());
}

void MainWindow::onRemove() {
    controller->removeArtifact(idInput->text().toStdString());
    refreshList(controller->getAll());
}

void MainWindow::onFilter() {
    auto matSpec = std::make_shared<MaterialSpecification>(materialInput->text().toStdString());
    auto ageSpec = std::make_shared<AgeSpecification>(ageInput->text().toInt());
    OrSpecification combined(matSpec, ageSpec);

    std::vector<Artifact> filtered;
    for (const auto& a : controller->getAll()) {
        if (combined.isSatisfiedBy(a))
            filtered.push_back(a);
    }
    refreshList(filtered);
}

void MainWindow::onUndo() {
    controller->undo();
    refreshList(controller->getAll());
}

void MainWindow::onRedo() {
    controller->redo();
    refreshList(controller->getAll());
}
