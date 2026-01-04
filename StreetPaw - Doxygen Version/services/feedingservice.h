#ifndef FEEDINGSERVICE_H
#define FEEDINGSERVICE_H

#include "feedinglog.h"
#include "feedingrepository.h"
#include "feedingspot.h"
#include <QList>
#include <QString>
#include <optional>

/**
 * @brief Service class for managing feeding spots and logs.
 *
 * Handles operations related to feeding locations, recording feeding events,
 * and tracking food requirements.
 */
class FeedingService {
public:
  /**
   * @brief Gets the singleton instance of FeedingService.
   * @return Reference to the singleton instance.
   */
  static FeedingService &instance();

  // Feeding Spots
  /**
   * @brief Creates a new feeding spot.
   * @param spot The feeding spot details.
   * @return The ID of the newly created spot.
   */
  int addFeedingSpot(const FeedingSpot &spot);
  bool updateFeedingSpot(const FeedingSpot &spot);
  bool deleteFeedingSpot(int id);
  std::optional<FeedingSpot> getFeedingSpot(int id);
  QList<FeedingSpot> getAllFeedingSpots();
  QList<FeedingSpot> getActiveFeedingSpots();
  QList<FeedingSpot> getSpotsNeedingFeeding();
  QList<FeedingSpot> getSpotsByCaretaker(int caretakerId);

  // Feeding Logs
  /**
   * @brief Logs a feeding event at a spot.
   * @param log The feeding log details.
   * @return The ID of the created log entry.
   */
  int logFeeding(const FeedingLog &log);
  QList<FeedingLog> getLogsBySpot(int spotId);
  QList<FeedingLog> getLogsByCaretaker(int caretakerId);
  QList<FeedingLog> getRecentLogs(int limit = 50);

  // Quick Actions
  /**
   * @brief Quickly logs a feeding event with minimal info.
   * @param spotId The ID of the feeding spot.
   * @param caretakerId The ID of the user feeding.
   * @param notes Optional notes about the feeding.
   * @return The ID of the created log entry.
   */
  int quickFeed(int spotId, int caretakerId, const QString &notes = "");

  // Statistics
  int getActiveSpotCount();
  int getTotalFeedingsCount();
  int getTodayFeedingsCount();
  int getSpotsNeedingFeedingCount();

private:
  FeedingService() = default;
  ~FeedingService() = default;
  FeedingService(const FeedingService &) = delete;
  FeedingService &operator=(const FeedingService &) = delete;

  FeedingRepository m_repository;
};

#endif // FEEDINGSERVICE_H
