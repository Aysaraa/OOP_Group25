#ifndef STATSSERVICE_H
#define STATSSERVICE_H

#include <QMap>
#include <QString>

/**
 * @brief Data structure holding aggregate statistics for the dashboard.
 */
struct DashboardStats {
  // Animals
  int totalAnimals = 0;
  int catCount = 0;
  int dogCount = 0;
  int adoptableCount = 0;
  int adoptedCount = 0;
  int needsMedicalCount = 0;

  // Feeding
  int activeFeedingSpots = 0;
  int feedingsToday = 0;
  int spotsNeedingFeeding = 0;

  // Emergency
  int openEmergencies = 0;
  int criticalEmergencies = 0;

  // Users
  int totalUsers = 0;
  int volunteerCount = 0;
  int vetCount = 0;
};

/**
 * @brief Service class for aggregating system statistics.
 *
 * providing a centralized way to retrieve counts and metrics for the dashboard.
 */
class StatsService {
public:
  /**
   * @brief Gets the singleton instance of StatsService.
   * @return Reference to the singleton instance.
   */
  static StatsService &instance();

  // Get all dashboard stats at once
  /**
   * @brief Retrieves all dashboard statistics in a single call.
   * @return A filled DashboardStats structure.
   */
  DashboardStats getDashboardStats();

  // Individual stats
  int getTotalAnimals();
  int getCatCount();
  int getDogCount();
  int getAdoptableCount();
  int getAdoptedCount();

  int getActiveFeedingSpots();
  int getFeedingsToday();
  int getSpotsNeedingFeeding();

  int getOpenEmergencies();
  int getCriticalEmergencies();

  int getTotalUsers();
  int getVolunteerCount();
  int getVetCount();

private:
  StatsService() = default;
  ~StatsService() = default;
  StatsService(const StatsService &) = delete;
  StatsService &operator=(const StatsService &) = delete;
};

#endif // STATSSERVICE_H
