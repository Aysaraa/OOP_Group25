#ifndef FEEDINGREPOSITORY_H
#define FEEDINGREPOSITORY_H

#include "baserepository.h"
#include "feedinglog.h"
#include "feedingspot.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing FeedingSpots and FeedingLogs.
 *
 * Handles database operations related to feeding locations and feeding events.
 */
class FeedingRepository : public BaseRepository {
public:
  FeedingRepository() = default;

  // FeedingSpot CRUD
  /**
   * @brief Saves a new or existing feeding spot.
   * @param spot The feeding spot data.
   * @return The ID of the saved spot, or -1 on failure.
   */
  int saveSpot(const FeedingSpot &spot);
  bool updateSpot(const FeedingSpot &spot);
  bool removeSpot(int id);

  // FeedingSpot Queries
  /**
   * @brief Finds a feeding spot by its unique ID.
   * @param id The ID of the spot.
   * @return An optional containing the FeedingSpot if found.
   */
  std::optional<FeedingSpot> findSpotById(int id);
  QList<FeedingSpot> findAllSpots();
  QList<FeedingSpot> findSpotsByCaretaker(int caretakerId);
  QList<FeedingSpot> findActiveSpots();
  QList<FeedingSpot> findSpotsNeedingFeeding();

  // FeedingLog CRUD
  /**
   * @brief Saves a feeding log entry.
   * @param log The feeding log details.
   * @return The ID of the saved log, or -1 on failure.
   */
  int saveLog(const FeedingLog &log);
  bool removeLog(int id);

  // FeedingLog Queries
  /**
   * @brief Finds feeding logs executed at a specific spot.
   * @param spotId The ID of the feeding spot.
   * @return A list of feeding logs for that spot.
   */
  QList<FeedingLog> findLogsBySpot(int spotId);
  QList<FeedingLog> findLogsByCaretaker(int caretakerId);
  QList<FeedingLog> findLogsByAnimal(int animalId);
  QList<FeedingLog> findRecentLogs(int limit = 50);

  // Statistics
  int countActiveSpots();
  int countTotalFeedings();
  int countFeedingsToday();

private:
  FeedingSpot mapToSpot(const QSqlQuery &query);
  FeedingLog mapToLog(const QSqlQuery &query);
};

#endif // FEEDINGREPOSITORY_H
