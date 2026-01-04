#ifndef NOTIFICATIONREPOSITORY_H
#define NOTIFICATIONREPOSITORY_H

#include "baserepository.h"
#include "notification.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing Notification data.
 *
 * Handles creation, retrieval, and status updates for user notifications.
 */
class NotificationRepository : public BaseRepository {
public:
  /**
   * @brief Gets the singleton instance of NotificationRepository.
   * @return Reference to the singleton instance.
   */
  static NotificationRepository &instance();

  // CRUD Operations
  /**
   * @brief Creates a new notification.
   * @param notification The notification details.
   * @return The ID of the created notification, or -1 on failure.
   */
  int create(const Notification &notification);
  bool update(const Notification &notification);
  bool remove(int id);
  std::optional<Notification> findById(int id);
  QList<Notification> findAll();

  // User-specific queries
  /**
   * @brief Finds notifications for a specific user.
   * @param userId The ID of the user.
   * @param limit The maximum number of notifications to retrieve.
   * @return A list of notifications for the user.
   */
  QList<Notification> findByUserId(int userId, int limit = 50);
  QList<Notification> findUnreadByUserId(int userId);
  int countUnreadByUserId(int userId);

  // Bulk operations
  /**
   * @brief Marks a specific notification as read.
   * @param id The notification ID.
   * @return True if successful, false otherwise.
   */
  bool markAsRead(int id);
  bool markAllAsReadForUser(int userId);
  bool deleteOlderThan(int days);
  bool deleteAllForUser(int userId);

private:
  NotificationRepository() = default;
  Notification mapToNotification(const QSqlQuery &query);
};

#endif // NOTIFICATIONREPOSITORY_H
