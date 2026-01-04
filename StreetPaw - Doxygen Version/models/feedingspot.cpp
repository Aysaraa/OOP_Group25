/**
 * @file feedingspot.cpp
 * @brief Implementation of the FeedingSpot class.
 */

#include "feedingspot.h"

FeedingSpot::FeedingSpot()
    : m_id(-1), m_latitude(0.0), m_longitude(0.0), m_capacity(10),
      m_caretakerId(-1), m_isActive(true) {}

FeedingSpot::FeedingSpot(int id, const QString &name, const QString &location)
    : m_id(id), m_name(name), m_location(location), m_latitude(0.0),
      m_longitude(0.0), m_capacity(10), m_caretakerId(-1), m_isActive(true) {}

QString FeedingSpot::getStatus() const {
  int hours = getHoursSinceLastFeeding();
  if (hours < 24)
    return "OK";
  if (hours < 48)
    return "Soon";
  return "Urgent";
}

bool FeedingSpot::needsFeeding() const {
  return getHoursSinceLastFeeding() >= 48;
}

int FeedingSpot::getHoursSinceLastFeeding() const {
  if (!m_lastFeedingTime.isValid())
    return 999;
  return m_lastFeedingTime.secsTo(QDateTime::currentDateTime()) / 3600;
}
