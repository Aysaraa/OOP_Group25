/**
 * @file notificationcontroller.cpp
 * @brief Implementation of the NotificationController class.
 */

#include "notificationcontroller.h"
#include "notificationservice.h"
#include <QDebug>

NotificationController::NotificationController(QObject *parent)
    : QObject(parent), m_currentUserId(-1) {
  connectToService();
}

void NotificationController::connectToService() {
  connect(&NotificationService::instance(),
          &NotificationService::notificationCreated, this,
          &NotificationController::onNotificationCreated);
  connect(&NotificationService::instance(),
          &NotificationService::unreadCountChanged, this,
          &NotificationController::onUnreadCountChanged);
}

QList<Notification> NotificationController::getNotifications(int limit) {
  if (m_currentUserId <= 0)
    return {};
  return NotificationService::instance().getNotificationsForUser(
      m_currentUserId, limit);
}

QList<Notification> NotificationController::getUnreadNotifications() {
  if (m_currentUserId <= 0)
    return {};
  return NotificationService::instance().getUnreadNotificationsForUser(
      m_currentUserId);
}

int NotificationController::getUnreadCount() {
  if (m_currentUserId <= 0)
    return 0;
  return NotificationService::instance().getUnreadCount(m_currentUserId);
}

bool NotificationController::markAsRead(int notificationId) {
  bool success = NotificationService::instance().markAsRead(notificationId);
  if (success) {
    emit unreadCountChanged(getUnreadCount());
  }
  return success;
}

bool NotificationController::markAllAsRead() {
  if (m_currentUserId <= 0)
    return false;
  return NotificationService::instance().markAllAsRead(m_currentUserId);
}

void NotificationController::notifyEmergencyReported(int emergencyId,
                                                     const QString &location) {
  // Notify all admins and vets (simplified: notify current user for demo)
  if (m_currentUserId > 0) {
    NotificationService::instance().notifyEmergencyReported(
        m_currentUserId, emergencyId, location);
  }
}

void NotificationController::notifyEmergencyAssigned(
    int vetUserId, int emergencyId, const QString &animalName) {
  NotificationService::instance().notifyEmergencyAssigned(
      vetUserId, emergencyId, animalName);
}

void NotificationController::notifyAdoptionApproved(int applicantId,
                                                    int applicationId,
                                                    const QString &animalName) {
  NotificationService::instance().notifyAdoptionApproved(
      applicantId, applicationId, animalName);
}

void NotificationController::notifyAdoptionRejected(int applicantId,
                                                    int applicationId,
                                                    const QString &animalName) {
  NotificationService::instance().notifyAdoptionRejected(
      applicantId, applicationId, animalName);
}

void NotificationController::onNotificationCreated(
    int userId, const Notification &notification) {
  if (userId == m_currentUserId) {
    emit notificationReceived(notification);
  }
}

void NotificationController::onUnreadCountChanged(int userId, int count) {
  if (userId == m_currentUserId) {
    emit unreadCountChanged(count);
  }
}
