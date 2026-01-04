/**
 * @file dashboardcontroller.cpp
 * @brief Implementation of the DashboardController class.
 */

#include "dashboardcontroller.h"
#include <QDebug>

DashboardController::DashboardController(QObject *parent)
    : QObject(parent), m_service(StatsService::instance()) {}

DashboardStats DashboardController::getStats() {
  return m_service.getDashboardStats();
}

int DashboardController::getTotalAnimals() {
  return m_service.getTotalAnimals();
}

int DashboardController::getCatCount() { return m_service.getCatCount(); }

int DashboardController::getDogCount() { return m_service.getDogCount(); }

int DashboardController::getAdoptableCount() {
  return m_service.getAdoptableCount();
}

int DashboardController::getActiveFeedingSpots() {
  return m_service.getActiveFeedingSpots();
}

int DashboardController::getFeedingsToday() {
  return m_service.getFeedingsToday();
}

int DashboardController::getOpenEmergencies() {
  return m_service.getOpenEmergencies();
}

int DashboardController::getCriticalEmergencies() {
  return m_service.getCriticalEmergencies();
}

void DashboardController::refreshStats() {
  DashboardStats stats = getStats();
  emit statsUpdated(stats);
  qInfo() << "[DashboardController] Stats refreshed";
}
