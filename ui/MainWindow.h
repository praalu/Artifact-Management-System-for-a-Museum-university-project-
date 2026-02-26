#pragma once
#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include "../controller/ArtifactController.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    ArtifactController* controller;

    QListWidget* listWidget;
    QLineEdit *idInput, *nameInput, *originInput, *ageInput, *materialInput;
    QPushButton *addButton, *updateButton, *removeButton, *filterButton, *undoButton, *redoButton;

    void setupUI();
    void refreshList(const std::vector<Artifact>& artifacts);

private slots:
    void onAdd();
    void onUpdate();
    void onRemove();
    void onFilter();
    void onUndo();
    void onRedo();

public:
    MainWindow(ArtifactController* controller, QWidget* parent = nullptr);
};
