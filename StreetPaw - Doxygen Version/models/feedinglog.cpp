/**
 * @file feedinglog.cpp
 * @brief Implementation of the FeedingLog class.
 */

#include "feedinglog.h"

FeedingLog::FeedingLog()
    : m_id(-1), m_feedingSpotId(-1), m_caretakerId(-1), m_animalId(-1),
      m_waterProvided(true) {
  m_feedingTime = QDateTime::currentDateTime();
}

FeedingLog::FeedingLog(int id, int feedingSpotId, int caretakerId)
    : m_id(id), m_feedingSpotId(feedingSpotId), m_caretakerId(caretakerId),
      m_animalId(-1), m_waterProvided(true) {
  m_feedingTime = QDateTime::currentDateTime();
}

QString FeedingLog::getSummary() const {
  return QString("Fed at %1 - %2, Water: %3")
      .arg(m_feedingTime.toString("yyyy-MM-dd hh:mm"))
      .arg(m_foodType)
      .arg(m_waterProvided ? "Yes" : "No");
}
