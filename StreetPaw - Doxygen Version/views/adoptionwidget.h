#ifndef ADOPTIONWIDGET_H
#define ADOPTIONWIDGET_H

#include "../models/adoptionapplication.h"
#include "../models/animal.h"
#include <QComboBox>
#include <QLabel>
#include <QList>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QWidget>

class AdoptionController;
class AnimalController;

/**
 * @brief Widget for managing adoptions.
 *
 * Displays adoption applications and adoptable animals, allowing
 * staff to manage the adoption process.
 */
class AdoptionWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AdoptionWidget.
   * @param adoptionController Controller for adoption operations.
   * @param animalController Controller for animal data.
   * @param parent The parent widget (optional).
   */
  explicit AdoptionWidget(AdoptionController *adoptionController,
                          AnimalController *animalController,
                          QWidget *parent = nullptr);
  ~AdoptionWidget() = default;

  /**
   * @brief Refreshes the data displayed in the widget.
   */
  void refreshData();
  /**
   * @brief Sets the current user's ID.
   * @param userId The user ID.
   */
  void setCurrentUserId(int userId) { m_currentUserId = userId; }

  /**
   * @brief Sets the current user's role.
   * @param role The user role.
   */
  void setCurrentUserRole(const QString &role) { m_currentUserRole = role; }

private slots:
  void onApplyClicked();
  void onViewApplicationClicked();
  void onApproveClicked();
  void onRejectClicked();
  void onFilterChanged();
  void onAdoptableTableSelectionChanged();
  void onApplicationsTableSelectionChanged();
  void onAdoptableTableDoubleClicked(int row, int column);

private:
  void setupUI();
  void setupStyles();
  void setupConnections();
  void loadAdoptableAnimals();
  void loadApplications();
  void populateAdoptableTable(const QList<Animal> &animals);
  void
  populateApplicationsTable(const QList<AdoptionApplication> &applications);
  void showApplicationDialog(int animalId);
  void updateButtonStates();
  int getSelectedAnimalId();
  int getSelectedApplicationId();

  // Controllers
  AdoptionController *m_adoptionController;
  AnimalController *m_animalController;

  // UI Components
  QTabWidget *m_tabWidget;

  // Adoptable Animals Tab
  QTableWidget *m_adoptableTable;
  QPushButton *m_applyBtn;
  QPushButton *m_refreshAdoptableBtn;
  QLabel *m_adoptableCountLabel;

  // Applications Tab
  QTableWidget *m_applicationsTable;
  QComboBox *m_statusFilter;
  QPushButton *m_viewApplicationBtn;
  QPushButton *m_approveBtn;
  QPushButton *m_rejectBtn;
  QPushButton *m_refreshApplicationsBtn;
  QLabel *m_applicationsCountLabel;

  // Data
  int m_currentUserId;
  QString m_currentUserRole;
  QList<Animal> m_adoptableAnimals;
  QList<AdoptionApplication> m_applications;
};

#endif // ADOPTIONWIDGET_H
