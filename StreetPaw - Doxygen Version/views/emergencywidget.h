#ifndef EMERGENCYWIDGET_H
#define EMERGENCYWIDGET_H

#include "../models/emergencycase.h"
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>

class EmergencyController;

/**
 * @brief Widget for managing emergency cases.
 *
 * Displays a list of reported emergencies with filtering options
 * and actions for response management.
 */
class EmergencyWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the EmergencyWidget.
   * @param controller The emergency controller.
   * @param parent The parent widget.
   */
  explicit EmergencyWidget(EmergencyController *controller,
                           QWidget *parent = nullptr);
  ~EmergencyWidget() = default;

  /**
   * @brief Refreshes the list of emergencies.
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
  void onReportClicked();
  void onViewClicked();
  void onAssignVetClicked();
  void onUpdateStatusClicked();
  void onCloseClicked();
  void onFilterChanged();
  void onTableSelectionChanged();
  void onTableDoubleClicked(int row, int column);
  void onControllerDataChanged();

private:
  void setupUI();
  void setupStyles();
  void setupConnections();
  void loadEmergencies();
  void applyFilters();
  void populateTable(const QList<EmergencyCase> &cases);
  void showReportDialog();
  void showDetailDialog(EmergencyCase *emergency);
  void updateButtonStates();
  int getSelectedCaseId();

  // Controller
  EmergencyController *m_controller;

  // UI Components
  QComboBox *m_statusFilter;
  QComboBox *m_severityFilter;
  QPushButton *m_reportBtn;
  QPushButton *m_viewBtn;
  QPushButton *m_assignVetBtn;
  QPushButton *m_updateStatusBtn;
  QPushButton *m_closeCaseBtn;
  QPushButton *m_refreshBtn;
  QTableWidget *m_table;
  QLabel *m_countLabel;
  QLabel *m_criticalLabel;

  // Data
  int m_currentUserId;
  QString m_currentUserRole;
  QList<EmergencyCase> m_emergencies;
  QList<EmergencyCase> m_filteredEmergencies;
};

#endif // EMERGENCYWIDGET_H
