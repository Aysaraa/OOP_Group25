#ifndef FEEDINGCONTROLLER_H
#define FEEDINGCONTROLLER_H

#include "feedinglog.h"
#include "feedingservice.h"
#include "feedingspot.h"
#include <QList>
#include <QObject>

/**
 * @brief Controller for feeding spots and logs.
 *
 * Interfaces with FeedingService to manage feeding locations and
 * track feeding activities.
 */
class FeedingController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the FeedingController.
   * @param parent The parent QObject (optional).
   */
  explicit FeedingController(QObject *parent = nullptr);
  ~FeedingController() = default;

  // Feeding Spot Operations
  /**
   * @brief Adds a new feeding spot.
   * @param spot The feeding spot details.
   * @return The ID of the new spot.
   */
  int addFeedingSpot(const FeedingSpot &spot);
  bool updateFeedingSpot(const FeedingSpot &spot);
  bool removeFeedingSpot(int id);

  // Query Operations
  QList<FeedingSpot> getAllFeedingSpots();
  QList<FeedingSpot> getActiveFeedingSpots();
  QList<FeedingSpot> getSpotsNeedingFeeding();
  QList<FeedingSpot> getSpotsByCaretaker(int caretakerId);
  std::optional<FeedingSpot> getFeedingSpotById(int id);

  // Feeding Log Operations
  /**
   * @brief Logs a feeding event.
   * @param log The feeding log details.
   * @return The ID of the log entry.
   */
  int logFeeding(const FeedingLog &log);
  int quickFeed(int spotId, int caretakerId, const QString &notes = "");
  QList<FeedingLog> getLogsBySpot(int spotId);
  QList<FeedingLog> getRecentLogs(int limit = 50);

  // Statistics
  int getActiveSpotCount();
  int getTodayFeedingsCount();

signals:
  /**
   * @brief Emitted when a feeding spot is added.
   * @param spotId The new spot ID.
   */
  void feedingSpotAdded(int spotId);
  void feedingSpotUpdated(int spotId);
  void feedingSpotRemoved(int spotId);
  void feedingLogged(int logId);
  void dataChanged();

private:
  FeedingService &m_service;
};

#endif // FEEDINGCONTROLLER_H
