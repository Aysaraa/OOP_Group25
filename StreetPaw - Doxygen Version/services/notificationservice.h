#ifndef NOTIFICATIONSERVICE_H
#define NOTIFICATIONSERVICE_H

#include "notification.h"
#include <QAudioOutput>
#include <QList>
#include <QMediaPlayer>
#include <QObject>

/**
 * @brief Service class for managing user notifications.
 *
 * Handles creation, distribution, and retrieval of notifications,
 * including playing sound alerts.
 */
class NotificationService : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Gets the singleton instance of NotificationService.
   * @return Reference to the singleton instance.
   */
  static NotificationService &instance();

  /**
   * @brief Retrieves a list of notifications for a user.
   * @param userId The ID of the user.
   * @param limit Maximum number of notifications to return.
   * @return List of Notification objects.
   */
  QList<Notification> getNotificationsForUser(int userId, int limit = 50);
  QList<Notification> getUnreadNotificationsForUser(int userId);
  int getUnreadCount(int userId);

  bool markAsRead(int notificationId);
  bool markAllAsRead(int userId);

  /**
   * @brief Creates a general notification for a user.
   * @param userId The recipient user ID.
   * @param title The title of the notification.
   * @param message The body text of the notification.
   * @param type The classification of the notification.
   * @return The ID of the created notification.
   */
  int createNotification(int userId, const QString &title,
                         const QString &message,
                         Notification::Type type = Notification::Type::Info);

  int notifyEmergencyReported(int userId, int emergencyId,
                              const QString &location);
  int notifyEmergencyAssigned(int userId, int emergencyId,
                              const QString &animalName);
  int notifyEmergencyResolved(int userId, int emergencyId);
  int notifyAdoptionSubmitted(int userId, int applicationId,
                              const QString &animalName);
  int notifyAdoptionApproved(int userId, int applicationId,
                             const QString &animalName);
  int notifyAdoptionRejected(int userId, int applicationId,
                             const QString &animalName);
  int notifyFeedingLogged(int userId, const QString &spotName);
  int notifyAnimalRegistered(int userId, const QString &animalName);

  void setSoundEnabled(bool enabled) { m_soundEnabled = enabled; }
  bool isSoundEnabled() const { return m_soundEnabled; }

  void playNotificationSound(int times = 1);

  bool cleanupOldNotifications(int daysOld = 30);

signals:
  /**
   * @brief Emitted when a new notification is created.
   * @param userId The recipient user ID.
   * @param notification The notification object.
   */
  void notificationCreated(int userId, const Notification &notification);

  /**
   * @brief Emitted when the unread count changes for a user.
   * @param userId The user ID.
   * @param count The new count of unread notifications.
   */
  void unreadCountChanged(int userId, int count);

private:
  NotificationService();
  ~NotificationService() = default;

  int createAndEmit(int userId, const QString &title, const QString &message,
                    Notification::Type type, const QString &entityType = "",
                    int entityId = -1);
  void initializeSound();

  QMediaPlayer *m_player;
  QAudioOutput *m_audioOutput;
  bool m_soundEnabled;
  bool m_soundInitialized;
};

#endif // NOTIFICATIONSERVICE_H
