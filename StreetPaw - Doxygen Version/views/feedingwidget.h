#ifndef FEEDINGWIDGET_H
#define FEEDINGWIDGET_H

#include "../models/feedinglog.h"
#include "../models/feedingspot.h"
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QWidget>

class FeedingController;

/**
 * @brief Widget for managing feeding operations.
 *
 * Manages feeding spots and feeding logs, allowing users to track
 * feeding activities.
 */
class FeedingWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the FeedingWidget.
   * @param controller The feeding controller.
   * @param parent The parent widget.
   */
  explicit FeedingWidget(FeedingController *controller,
                         QWidget *parent = nullptr);
  ~FeedingWidget() = default;

  /**
   * @brief Refreshes feeding data.
   */
  void refreshData();
  /**
   * @brief Sets the current user's ID.
   * @param userId The user ID.
   */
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
  void populateSpotsTable(const QList<FeedingSpot> &spots);
  void populateLogsTable(const QList<FeedingLog> &logs);
  void showSpotDialog(FeedingSpot *spot = nullptr);
  void showFeedingLogDialog(int spotId);
  void updateButtonStates();
  int getSelectedSpotId();

  // Controller
  FeedingController *m_controller;

  // UI Components
  QTabWidget *m_tabWidget;

  // Spots Tab
  QTableWidget *m_spotsTable;
  QPushButton *m_addSpotBtn;
  QPushButton *m_editSpotBtn;
  QPushButton *m_deleteSpotBtn;
  QPushButton *m_quickFeedBtn;
  QPushButton *m_logFeedingBtn;
  QPushButton *m_refreshSpotsBtn;
  QLabel *m_spotsCountLabel;

  // Logs Tab
  QTableWidget *m_logsTable;
  QPushButton *m_refreshLogsBtn;
  QLabel *m_logsCountLabel;

  // Data
  int m_currentUserId;
  QList<FeedingSpot> m_spots;
  QList<FeedingLog> m_logs;
};

#endif // FEEDINGWIDGET_H
