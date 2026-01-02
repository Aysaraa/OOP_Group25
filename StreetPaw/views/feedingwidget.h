#ifndef FEEDINGWIDGET_H
#define FEEDINGWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include "feedingspot.h"
#include "feedinglog.h"

class FeedingController;

class FeedingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FeedingWidget(FeedingController* controller, QWidget *parent = nullptr);
    ~FeedingWidget() = default;

    void refreshData();
    void setCurrentUserId(int userId) { m_currentUserId = userId; }

private slots:
    void onAddSpotClicked();
    void onEditSpotClicked();
    void onDeleteSpotClicked();
    void onQuickFeedClicked();
    void onLogFeedingClicked();
    void onSpotTableSelectionChanged();
    void onSpotTableDoubleClicked(int row, int column);
    void onControllerDataChanged();

private:
    void setupUI();
    void setupStyles();
    void setupConnections();
    void loadFeedingSpots();
    void loadFeedingLogs();
    void populateSpotsTable(const QList<FeedingSpot>& spots);
    void populateLogsTable(const QList<FeedingLog>& logs);
    void showSpotDialog(FeedingSpot* spot = nullptr);
    void showFeedingLogDialog(int spotId);
    void updateButtonStates();
    int getSelectedSpotId();

    // Controller
    FeedingController* m_controller;

    // UI Components
    QTabWidget* m_tabWidget;

    // Spots Tab
    QTableWidget* m_spotsTable;
    QPushButton* m_addSpotBtn;
    QPushButton* m_editSpotBtn;
    QPushButton* m_deleteSpotBtn;
    QPushButton* m_quickFeedBtn;
    QPushButton* m_logFeedingBtn;
    QPushButton* m_refreshSpotsBtn;
    QLabel* m_spotsCountLabel;

    // Logs Tab
    QTableWidget* m_logsTable;
    QPushButton* m_refreshLogsBtn;
    QLabel* m_logsCountLabel;

    // Data
    int m_currentUserId;
    QList<FeedingSpot> m_spots;
    QList<FeedingLog> m_logs;
};

#endif // FEEDINGWIDGET_H
