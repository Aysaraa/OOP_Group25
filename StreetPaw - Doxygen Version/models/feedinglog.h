#ifndef FEEDINGLOG_H
#define FEEDINGLOG_H

#include <QDateTime>
#include <QString>

/**
 * @brief Records a feeding event at a feeding spot.
 *
 * Logs details about who fed the animals, what food was given,
 * and if water was provided.
 */
class FeedingLog {
public:
  /** @brief Default constructor. */
  FeedingLog();
  /**
   * @brief Constructs a feeding log entry.
   * @param id The log entry ID.
   * @param feedingSpotId The ID of the spot being fed.
   * @param caretakerId The ID of the user who fed the animals.
   */
  FeedingLog(int id, int feedingSpotId, int caretakerId);

  // Getters
  int getId() const { return m_id; }
  int getFeedingSpotId() const { return m_feedingSpotId; }
  int getCaretakerId() const { return m_caretakerId; }
  int getAnimalId() const { return m_animalId; }
  QString getFoodType() const { return m_foodType; }
  QString getFoodAmount() const { return m_foodAmount; }
  bool isWaterProvided() const { return m_waterProvided; }
  QString getNotes() const { return m_notes; }
  QString getPhoto() const { return m_photo; }
  QDateTime getFeedingTime() const { return m_feedingTime; }
  QDateTime getCreatedAt() const { return m_createdAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setFeedingSpotId(int id) { m_feedingSpotId = id; }
  void setCaretakerId(int id) { m_caretakerId = id; }
  void setAnimalId(int id) { m_animalId = id; }
  void setFoodType(const QString &type) { m_foodType = type; }
  void setFoodAmount(const QString &amount) { m_foodAmount = amount; }
  void setWaterProvided(bool provided) { m_waterProvided = provided; }
  void setNotes(const QString &notes) { m_notes = notes; }
  void setPhoto(const QString &photo) { m_photo = photo; }
  void setFeedingTime(const QDateTime &time) { m_feedingTime = time; }

  // Utility
  QString getSummary() const;

private:
  int m_id;
  int m_feedingSpotId;
  int m_caretakerId;
  int m_animalId;
  QString m_foodType;
  QString m_foodAmount;
  bool m_waterProvided;
  QString m_notes;
  QString m_photo;
  QDateTime m_feedingTime;
  QDateTime m_createdAt;
};

#endif // FEEDINGLOG_H
