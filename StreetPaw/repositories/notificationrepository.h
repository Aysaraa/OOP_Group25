#ifndef NOTIFICATIONREPOSITORY_H
#define NOTIFICATIONREPOSITORY_H

#include "baserepository.h"
#include "notification.h"
#include <QList>
#include <optional>

class NotificationRepository : public BaseRepository
{
public:
    static NotificationRepository& instance();

    // CRUD Operations
    int create(const Notification& notification);
    bool update(const Notification& notification);
    bool remove(int id);
    std::optional<Notification> findById(int id);
    QList<Notification> findAll();

    // User-specific queries
    QList<Notification> findByUserId(int userId, int limit = 50);
    QList<Notification> findUnreadByUserId(int userId);
    int countUnreadByUserId(int userId);

    // Bulk operations
    bool markAsRead(int id);
    bool markAllAsReadForUser(int userId);
    bool deleteOlderThan(int days);
    bool deleteAllForUser(int userId);

private:
    NotificationRepository() = default;
    Notification mapToNotification(const QSqlQuery& query);
};

#endif // NOTIFICATIONREPOSITORY_H
