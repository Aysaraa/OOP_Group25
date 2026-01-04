#ifndef DASHBOARDCONTROLLER_H
#define DASHBOARDCONTROLLER_H

#include "statsservice.h"
#include <QObject>

/**
 * @brief Controller for the dashboard view.
 *
 * Provides access to aggregated system statistics for the dashboard UI.
 */
class DashboardController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the DashboardController.
   * @param parent The parent QObject (optional).
   */
  explicit DashboardController(QObject *parent = nullptr);
  ~DashboardController() = default;

  // Statistics
  /**
   * @brief Retrieves the current dashboard statistics.
   * @return A structure containing all dashboard stats.
   */
  DashboardStats getStats();

  // Individual stats
  int getTotalAnimals();
  int getCatCount();
  int getDogCount();
  int getAdoptableCount();
  int getActiveFeedingSpots();
  int getFeedingsToday();
  int getOpenEmergencies();
  int getCriticalEmergencies();

signals:
  /**
   * @brief Emitted when dashboard stats are updated.
   * @param stats The up-to-date statistics.
   */
  void statsUpdated(const DashboardStats &stats);

public slots:
  /**
   * @brief Triggers a refresh of the statistics.
   */
  void refreshStats();

private:
  StatsService &m_service;
};

#endif // DASHBOARDCONTROLLER_H
