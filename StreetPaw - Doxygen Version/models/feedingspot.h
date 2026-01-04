#ifndef FEEDINGSPOT_H
#define FEEDINGSPOT_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents a physical location where animals are fed.
 *
 * Stores location details, capacity, and current status of the feeding spot.
 */
class FeedingSpot {
public:
  /** @brief Default constructor. */
  FeedingSpot();
  /**
   * @brief Constructs a feeding spot with basic info.
   * @param id The spot ID.
   * @param name The name of the spot.
   * @param location The physical address or description.
   */
  FeedingSpot(int id, const QString &name, const QString &location);

  // Getters
  int getId() const { return m_id; }
  QString getName() const { return m_name; }
  QString getLocation() const { return m_location; }
  double getLatitude() const { return m_latitude; }
  double getLongitude() const { return m_longitude; }
  QString getDescription() const { return m_description; }
  QString getPhoto() const { return m_photo; }
  int getCapacity() const { return m_capacity; }
  int getCaretakerId() const { return m_caretakerId; }
  bool isActive() const { return m_isActive; }
  QDateTime getLastFeedingTime() const { return m_lastFeedingTime; }
  QDateTime getCreatedAt() const { return m_createdAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setName(const QString &name) { m_name = name; }
  void setLocation(const QString &location) { m_location = location; }
  void setLatitude(double lat) { m_latitude = lat; }
  void setLongitude(double lng) { m_longitude = lng; }
  void setDescription(const QString &desc) { m_description = desc; }
  void setPhoto(const QString &photo) { m_photo = photo; }
  void setCapacity(int capacity) { m_capacity = capacity; }
  void setCaretakerId(int id) { m_caretakerId = id; }
  void setActive(bool active) { m_isActive = active; }
  void setLastFeedingTime(const QDateTime &time) { m_lastFeedingTime = time; }

  // Utility
  QString getStatus() const;
  bool needsFeeding() const;
  int getHoursSinceLastFeeding() const;

private:
  int m_id;
  QString m_name;
  QString m_location;
  double m_latitude;
  double m_longitude;
  QString m_description;
  QString m_photo;
  int m_capacity;
  int m_caretakerId;
  bool m_isActive;
  QDateTime m_lastFeedingTime;
  QDateTime m_createdAt;
  QDateTime m_updatedAt;
};

#endif // FEEDINGSPOT_H
