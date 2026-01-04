/**
 * @file notificationservice.cpp
 * @brief Implementation of the NotificationService class.
 */

#include "notificationservice.h"
#include "notificationrepository.h"
#include <QDebug>
#include <QFile>
#include <QUrl>

#include <QTimer>

NotificationService::NotificationService()
    : m_player(nullptr), m_audioOutput(nullptr), m_soundEnabled(true),
      m_soundInitialized(false) {}

NotificationService &NotificationService::instance() {
  static NotificationService instance;
  return instance;
}

void NotificationService::initializeSound() {
  if (m_soundInitialized)
    return;

  m_player = new QMediaPlayer(this);
  m_audioOutput = new QAudioOutput(this);
  m_player->setAudioOutput(m_audioOutput);
  m_audioOutput->setVolume(0.5f);

#ifdef Q_OS_MACOS
  QString soundPath = "/System/Library/Sounds/Ping.aiff";
#elif defined(Q_OS_WIN)
  QString soundPath = "C:/Windows/Media/notify.wav";
#else
  QString soundPath = "/usr/share/sounds/freedesktop/stereo/message.oga";
#endif

  if (QFile::exists(soundPath)) {
    m_player->setSource(QUrl::fromLocalFile(soundPath));
    m_soundInitialized = true;
    qDebug() << "[NotificationService] Sound initialized:" << soundPath;
  } else {
    qWarning() << "[NotificationService] Sound file not found:" << soundPath;
  }
}

void NotificationService::playNotificationSound(int times) {
  if (!m_soundEnabled)
    return;

  if (!m_soundInitialized) {
    initializeSound();
  }

  if (m_player && m_soundInitialized) {
    m_player->setPosition(0);
    m_player->play();

    for (int i = 1; i < times; ++i) {
      QTimer::singleShot(i * 400, this, [this]() {
        if (m_player) {
          m_player->setPosition(0);
          m_player->play();
        }
      });
    }

    qDebug() << "[NotificationService] Playing sound" << times << "time(s)";
  }
}

QList<Notification> NotificationService::getNotificationsForUser(int userId,
                                                                 int limit) {
  return NotificationRepository::instance().findByUserId(userId, limit);
}

QList<Notification>
NotificationService::getUnreadNotificationsForUser(int userId) {
  return NotificationRepository::instance().findUnreadByUserId(userId);
}

int NotificationService::getUnreadCount(int userId) {
  return NotificationRepository::instance().countUnreadByUserId(userId);
}

bool NotificationService::markAsRead(int notificationId) {
  return NotificationRepository::instance().markAsRead(notificationId);
}

bool NotificationService::markAllAsRead(int userId) {
  bool success =
      NotificationRepository::instance().markAllAsReadForUser(userId);
  if (success) {
    emit unreadCountChanged(userId, 0);
  }
  return success;
}

int NotificationService::createNotification(int userId, const QString &title,
                                            const QString &message,
                                            Notification::Type type) {
  return createAndEmit(userId, title, message, type);
}

int NotificationService::createAndEmit(int userId, const QString &title,
                                       const QString &message,
                                       Notification::Type type,
                                       const QString &entityType,
                                       int entityId) {
  Notification notif;
  notif.setUserId(userId);
  notif.setTitle(title);
  notif.setMessage(message);
  notif.setType(type);
  notif.setRelatedEntityType(entityType);
  notif.setRelatedEntityId(entityId);

  int id = NotificationRepository::instance().create(notif);

  if (id > 0) {
    notif.setId(id);

    playNotificationSound();

    emit notificationCreated(userId, notif);

    int unreadCount = getUnreadCount(userId);
    emit unreadCountChanged(userId, unreadCount);

    qDebug() << "[NotificationService] Created notification for user" << userId
             << ":" << title;
  }

  return id;
}

int NotificationService::notifyEmergencyReported(int userId, int emergencyId,
                                                 const QString &location) {
  return createAndEmit(userId, "New Emergency Reported",
                       QString("An emergency has been reported at %1. Please "
                               "check the Emergency page.")
                           .arg(location),
                       Notification::Type::Emergency, "emergency", emergencyId);
}

int NotificationService::notifyEmergencyAssigned(int userId, int emergencyId,
                                                 const QString &animalName) {
  return createAndEmit(
      userId, "Emergency Assigned to You",
      QString("You have been assigned to handle the emergency case for %1.")
          .arg(animalName),
      Notification::Type::Warning, "emergency", emergencyId);
}

int NotificationService::notifyEmergencyResolved(int userId, int emergencyId) {
  return createAndEmit(
      userId, "Emergency Resolved",
      "An emergency case you were involved with has been resolved.",
      Notification::Type::Success, "emergency", emergencyId);
}

int NotificationService::notifyAdoptionSubmitted(int userId, int applicationId,
                                                 const QString &animalName) {
  return createAndEmit(
      userId, "Adoption Application Received",
      QString(
          "Your adoption application for %1 has been submitted successfully.")
          .arg(animalName),
      Notification::Type::Info, "adoption", applicationId);
}

int NotificationService::notifyAdoptionApproved(int userId, int applicationId,
                                                const QString &animalName) {
  return createAndEmit(userId, "Adoption Approved!",
                       QString("Congratulations! Your adoption application for "
                               "%1 has been approved!")
                           .arg(animalName),
                       Notification::Type::Success, "adoption", applicationId);
}

int NotificationService::notifyAdoptionRejected(int userId, int applicationId,
                                                const QString &animalName) {
  return createAndEmit(
      userId, "Adoption Application Update",
      QString(
          "Unfortunately, your adoption application for %1 was not approved.")
          .arg(animalName),
      Notification::Type::Error, "adoption", applicationId);
}

int NotificationService::notifyFeedingLogged(int userId,
                                             const QString &spotName) {
  return createAndEmit(
      userId, "Feeding Logged",
      QString("Feeding has been logged at %1. Thank you for caring!")
          .arg(spotName),
      Notification::Type::Success, "feeding", -1);
}

int NotificationService::notifyAnimalRegistered(int userId,
                                                const QString &animalName) {
  return createAndEmit(
      userId, "Animal Registered",
      QString("%1 has been successfully registered in the system.")
          .arg(animalName),
      Notification::Type::Success, "animal", -1);
}

bool NotificationService::cleanupOldNotifications(int daysOld) {
  return NotificationRepository::instance().deleteOlderThan(daysOld);
}
