#ifndef ANIMALSWIDGET_H
#define ANIMALSWIDGET_H

#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>

#include "../models/animal.h"

class AnimalController;

/**
 * @brief Widget for listing and managing animals.
 *
 * Displays a list of animals with filtering and search capabilities.
 */
class AnimalsWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AnimalsWidget.
   * @param controller The animal controller.
   * @param parent The parent widget.
   */
  explicit AnimalsWidget(AnimalController *controller,
                         QWidget *parent = nullptr);

  /**
   * @brief Refreshes the animal list.
   */
  void refreshData();
  /**
   * @brief Sets the current user's ID.
   * @param userId The user ID.
   */
  void setCurrentUserId(int userId) { m_currentUserId = userId; }

  /**
   * @brief Sets the current user's role.
   * @param role The user role string.
   */
  void setCurrentUserRole(const QString &role) { m_currentUserRole = role; }

private slots:
  void onAddClicked();
  void onViewClicked();
  void onEditClicked();
  void onDeleteClicked();
  void onSearchTextChanged(const QString &text);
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
  void populateTable(const QList<Animal> &animals);
  void updateButtonStates();
  int getSelectedAnimalId();
  void showAnimalDialog(Animal *animal);

  AnimalController *m_controller;
  int m_currentUserId;
  QString m_currentUserRole;

  QList<Animal> m_animals;
  QList<Animal> m_filteredAnimals;

  // UI Elements
  QLineEdit *m_searchInput;
  QComboBox *m_speciesFilter;
  QComboBox *m_statusFilter;
  QPushButton *m_addBtn;
  QPushButton *m_viewBtn;
  QPushButton *m_editBtn;
  QPushButton *m_deleteBtn;
  QPushButton *m_refreshBtn;
  QTableWidget *m_table;
  QLabel *m_countLabel;
};

#endif // ANIMALSWIDGET_H
