#ifndef NOTIFICATIONCONTROLLER_H
#define NOTIFICATIONCONTROLLER_H

#include "notification.h"
#include <QObject>

/**
 * @brief Controller for user notifications.
 *
 * Manages the display and flow of notifications for the current user.
 */
class NotificationController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the NotificationController.
   * @param parent The parent QObject (optional).
   */
  explicit NotificationController(QObject *parent = nullptr);
  ~NotificationController() = default;

  // For UI
  /**
   * @brief Retrieves notifications for the current user.
   * @param limit Maximum number of notifications.
   * @return List of notifications.
   */
  QList<Notification> getNotifications(int limit = 20);
  QList<Notification> getUnreadNotifications();
  int getUnreadCount();

  // Actions
  bool markAsRead(int notificationId);
  bool markAllAsRead();

  // Create (called from other controllers)
  /**
   * @brief Notifies users about a reported emergency.
   * @param emergencyId The emergency ID.
   * @param location The location description.
   */
  void notifyEmergencyReported(int emergencyId, const QString &location);
  void notifyEmergencyAssigned(int vetUserId, int emergencyId,
                               const QString &animalName);
  void notifyAdoptionApproved(int applicantId, int applicationId,
                              const QString &animalName);
  void notifyAdoptionRejected(int applicantId, int applicationId,
                              const QString &animalName);

  void setCurrentUserId(int userId) { m_currentUserId = userId; }
  int getCurrentUserId() const { return m_currentUserId; }

signals:
  /**
   * @brief Emitted when a new notification is received.
   * @param notification The notification object.
   */
  void notificationReceived(const Notification &notification);
  void unreadCountChanged(int count);

private slots:
  void onNotificationCreated(int userId, const Notification &notification);
  void onUnreadCountChanged(int userId, int count);

private:
  int m_currentUserId;
  void connectToService();
};

#endif // NOTIFICATIONCONTROLLER_H
