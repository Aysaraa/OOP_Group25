#ifndef ANIMALSWIDGET_H
#define ANIMALSWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

#include "animal.h"

class AnimalController;

class AnimalsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AnimalsWidget(AnimalController* controller, QWidget *parent = nullptr);

    void refreshData();
    void setCurrentUserId(int userId) { m_currentUserId = userId; }
    void setCurrentUserRole(const QString& role) { m_currentUserRole = role; }

private slots:
    void onAddClicked();
    void onViewClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString& text);
    void onFilterChanged();
    void onTableSelectionChanged();
    void onTableDoubleClicked(int row, int column);
    void onControllerDataChanged();

private:
    void setupUI();
    void setupStyles();
    void setupConnections();
    void loadAnimals();
    void applyFilters();
    void populateTable(const QList<Animal>& animals);
    void updateButtonStates();
    int getSelectedAnimalId();
    void showAnimalDialog(Animal* animal);

    AnimalController* m_controller;
    int m_currentUserId;
    QString m_currentUserRole;

    QList<Animal> m_animals;
    QList<Animal> m_filteredAnimals;

    // UI Elements
    QLineEdit* m_searchInput;
    QComboBox* m_speciesFilter;
    QComboBox* m_statusFilter;
    QPushButton* m_addBtn;
    QPushButton* m_viewBtn;
    QPushButton* m_editBtn;
    QPushButton* m_deleteBtn;
    QPushButton* m_refreshBtn;
    QTableWidget* m_table;
    QLabel* m_countLabel;
};

#endif // ANIMALSWIDGET_H
