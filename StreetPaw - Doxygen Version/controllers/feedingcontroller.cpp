/**
 * @file feedingcontroller.cpp
 * @brief Implementation of the FeedingController class.
 */

#include "feedingcontroller.h"
#include <QDebug>

FeedingController::FeedingController(QObject *parent)
    : QObject(parent), m_service(FeedingService::instance()) {}

int FeedingController::addFeedingSpot(const FeedingSpot &spot) {
  int id = m_service.addFeedingSpot(spot);
  if (id > 0) {
    emit feedingSpotAdded(id);
    emit dataChanged();
    qInfo() << "[FeedingController] Feeding spot added, ID:" << id;
  }
  return id;
}

bool FeedingController::updateFeedingSpot(const FeedingSpot &spot) {
  bool success = m_service.updateFeedingSpot(spot);
  if (success) {
    emit feedingSpotUpdated(spot.getId());
    emit dataChanged();
    qInfo() << "[FeedingController] Feeding spot updated, ID:" << spot.getId();
  }
  return success;
}

bool FeedingController::removeFeedingSpot(int id) {
  bool success = m_service.deleteFeedingSpot(id);
  if (success) {
    emit feedingSpotRemoved(id);
    emit dataChanged();
    qInfo() << "[FeedingController] Feeding spot removed, ID:" << id;
  }
  return success;
}

QList<FeedingSpot> FeedingController::getAllFeedingSpots() {
  return m_service.getAllFeedingSpots();
}

QList<FeedingSpot> FeedingController::getActiveFeedingSpots() {
  return m_service.getActiveFeedingSpots();
}

QList<FeedingSpot> FeedingController::getSpotsNeedingFeeding() {
  return m_service.getSpotsNeedingFeeding();
}

QList<FeedingSpot> FeedingController::getSpotsByCaretaker(int caretakerId) {
  return m_service.getSpotsByCaretaker(caretakerId);
}

std::optional<FeedingSpot> FeedingController::getFeedingSpotById(int id) {
  return m_service.getFeedingSpot(id);
}

int FeedingController::logFeeding(const FeedingLog &log) {
  int id = m_service.logFeeding(log);
  if (id > 0) {
    emit feedingLogged(id);
    emit dataChanged();
    qInfo() << "[FeedingController] Feeding logged, ID:" << id;
  }
  return id;
}

int FeedingController::quickFeed(int spotId, int caretakerId,
                                 const QString &notes) {
  int id = m_service.quickFeed(spotId, caretakerId, notes);
  if (id > 0) {
    emit feedingLogged(id);
    emit dataChanged();
  }
  return id;
}

QList<FeedingLog> FeedingController::getLogsBySpot(int spotId) {
  return m_service.getLogsBySpot(spotId);
}

QList<FeedingLog> FeedingController::getRecentLogs(int limit) {
  return m_service.getRecentLogs(limit);
}

int FeedingController::getActiveSpotCount() {
  return m_service.getActiveSpotCount();
}

int FeedingController::getTodayFeedingsCount() {
  return m_service.getTodayFeedingsCount();
}
