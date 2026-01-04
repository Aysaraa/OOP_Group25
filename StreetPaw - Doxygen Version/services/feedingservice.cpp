/**
 * @file feedingservice.cpp
 * @brief Implementation of the FeedingService class.
 */

#include "feedingservice.h"
#include <QDateTime>
#include <QDebug>

FeedingService &FeedingService::instance() {
  static FeedingService instance;
  return instance;
}

int FeedingService::addFeedingSpot(const FeedingSpot &spot) {
  int id = m_repository.saveSpot(spot);
  if (id > 0) {
    qInfo() << "Feeding spot added:" << spot.getName() << "(ID:" << id << ")";
  }
  return id;
}

bool FeedingService::updateFeedingSpot(const FeedingSpot &spot) {
  bool success = m_repository.updateSpot(spot);
  if (success) {
    qInfo() << "Feeding spot updated:" << spot.getName();
  }
  return success;
}

bool FeedingService::deleteFeedingSpot(int id) {
  bool success = m_repository.removeSpot(id);
  if (success) {
    qInfo() << "Feeding spot deleted, ID:" << id;
  }
  return success;
}

std::optional<FeedingSpot> FeedingService::getFeedingSpot(int id) {
  return m_repository.findSpotById(id);
}

QList<FeedingSpot> FeedingService::getAllFeedingSpots() {
  return m_repository.findAllSpots();
}

QList<FeedingSpot> FeedingService::getActiveFeedingSpots() {
  return m_repository.findActiveSpots();
}

QList<FeedingSpot> FeedingService::getSpotsNeedingFeeding() {
  return m_repository.findSpotsNeedingFeeding();
}

QList<FeedingSpot> FeedingService::getSpotsByCaretaker(int caretakerId) {
  return m_repository.findSpotsByCaretaker(caretakerId);
}

int FeedingService::logFeeding(const FeedingLog &log) {
  int id = m_repository.saveLog(log);
  if (id > 0) {
    qInfo() << "Feeding logged at spot ID:" << log.getFeedingSpotId();
  }
  return id;
}

QList<FeedingLog> FeedingService::getLogsBySpot(int spotId) {
  return m_repository.findLogsBySpot(spotId);
}

QList<FeedingLog> FeedingService::getLogsByCaretaker(int caretakerId) {
  return m_repository.findLogsByCaretaker(caretakerId);
}

QList<FeedingLog> FeedingService::getRecentLogs(int limit) {
  return m_repository.findRecentLogs(limit);
}

int FeedingService::quickFeed(int spotId, int caretakerId,
                              const QString &notes) {
  FeedingLog log;
  log.setFeedingSpotId(spotId);
  log.setCaretakerId(caretakerId);
  log.setFoodType("Standard");
  log.setFoodAmount("Normal");
  log.setWaterProvided(true);
  log.setNotes(notes);
  log.setFeedingTime(QDateTime::currentDateTime());

  return logFeeding(log);
}

int FeedingService::getActiveSpotCount() {
  return m_repository.countActiveSpots();
}

int FeedingService::getTotalFeedingsCount() {
  return m_repository.countTotalFeedings();
}

int FeedingService::getTodayFeedingsCount() {
  return m_repository.countFeedingsToday();
}

int FeedingService::getSpotsNeedingFeedingCount() {
  return m_repository.findSpotsNeedingFeeding().count();
}
