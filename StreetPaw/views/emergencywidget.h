#ifndef EMERGENCYWIDGET_H
#define EMERGENCYWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include "emergencycase.h"

class EmergencyController;

class EmergencyWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EmergencyWidget(EmergencyController* controller, QWidget *parent = nullptr);
    ~EmergencyWidget() = default;

    void refreshData();
    void setCurrentUserId(int userId) { m_currentUserId = userId; }
    void setCurrentUserRole(const QString& role) { m_currentUserRole = role; }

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
    void populateTable(const QList<EmergencyCase>& cases);
    void showReportDialog();
    void showDetailDialog(EmergencyCase* emergency);
    void updateButtonStates();
    int getSelectedCaseId();

    // Controller
    EmergencyController* m_controller;

    // UI Components
    QComboBox* m_statusFilter;
    QComboBox* m_severityFilter;
    QPushButton* m_reportBtn;
    QPushButton* m_viewBtn;
    QPushButton* m_assignVetBtn;
    QPushButton* m_updateStatusBtn;
    QPushButton* m_closeCaseBtn;
    QPushButton* m_refreshBtn;
    QTableWidget* m_table;
    QLabel* m_countLabel;
    QLabel* m_criticalLabel;

    // Data
    int m_currentUserId;
    QString m_currentUserRole;
    QList<EmergencyCase> m_emergencies;
    QList<EmergencyCase> m_filteredEmergencies;
};

#endif // EMERGENCYWIDGET_H
