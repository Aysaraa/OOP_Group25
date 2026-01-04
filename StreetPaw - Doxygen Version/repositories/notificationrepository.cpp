/**
 * @file notificationrepository.cpp
 * @brief Implementation of the NotificationRepository class.
 */

#include "notificationrepository.h"
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

NotificationRepository &NotificationRepository::instance() {
  static NotificationRepository instance;
  return instance;
}

int NotificationRepository::create(const Notification &notification) {
  QSqlQuery query(database()); // getDatabase() -> database()
  query.prepare(R"(
        INSERT INTO notifications
        (user_id, title, message, type, related_entity_type, related_entity_id, is_read, created_at)
        VALUES (?, ?, ?, ?, ?, ?, 0, CURRENT_TIMESTAMP)
    )");

  query.addBindValue(notification.getUserId());
  query.addBindValue(notification.getTitle());
  query.addBindValue(notification.getMessage());
  query.addBindValue(Notification::typeToString(notification.getType()));
  query.addBindValue(notification.getRelatedEntityType().isEmpty()
                         ? QVariant()
                         : notification.getRelatedEntityType());
  query.addBindValue(notification.getRelatedEntityId() > 0
                         ? notification.getRelatedEntityId()
                         : QVariant());

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Create failed:"
               << query.lastError().text();
    return -1;
  }

  int newId = query.lastInsertId().toInt();
  qDebug() << "[NotificationRepository] Created notification ID:" << newId;
  return newId;
}

bool NotificationRepository::update(const Notification &notification) {
  QSqlQuery query(database());
  query.prepare(R"(
        UPDATE notifications SET
            title = ?,
            message = ?,
            type = ?,
            is_read = ?
        WHERE id = ?
    )");

  query.addBindValue(notification.getTitle());
  query.addBindValue(notification.getMessage());
  query.addBindValue(Notification::typeToString(notification.getType()));
  query.addBindValue(notification.isRead() ? 1 : 0);
  query.addBindValue(notification.getId());

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Update failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

bool NotificationRepository::remove(int id) {
  QSqlQuery query(database());
  query.prepare("DELETE FROM notifications WHERE id = ?");
  query.addBindValue(id);

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Remove failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

std::optional<Notification> NotificationRepository::findById(int id) {
  QSqlQuery query(database());
  query.prepare("SELECT * FROM notifications WHERE id = ?");
  query.addBindValue(id);

  if (query.exec() && query.next()) {
    return mapToNotification(query);
  }

  return std::nullopt;
}

QList<Notification> NotificationRepository::findAll() {
  QList<Notification> notifications;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM notifications ORDER BY created_at DESC");

  if (query.exec()) {
    while (query.next()) {
      notifications.append(mapToNotification(query));
    }
  }

  return notifications;
}

QList<Notification> NotificationRepository::findByUserId(int userId,
                                                         int limit) {
  QList<Notification> notifications;
  QSqlQuery query(database());
  query.prepare(R"(
        SELECT * FROM notifications
        WHERE user_id = ?
        ORDER BY created_at DESC
        LIMIT ?
    )");
  query.addBindValue(userId);
  query.addBindValue(limit);

  if (query.exec()) {
    while (query.next()) {
      notifications.append(mapToNotification(query));
    }
  }

  return notifications;
}

QList<Notification> NotificationRepository::findUnreadByUserId(int userId) {
  QList<Notification> notifications;
  QSqlQuery query(database());
  query.prepare(R"(
        SELECT * FROM notifications
        WHERE user_id = ? AND is_read = 0
        ORDER BY created_at DESC
    )");
  query.addBindValue(userId);

  if (query.exec()) {
    while (query.next()) {
      notifications.append(mapToNotification(query));
    }
  }

  return notifications;
}

int NotificationRepository::countUnreadByUserId(int userId) {
  QSqlQuery query(database());
  query.prepare(
      "SELECT COUNT(*) FROM notifications WHERE user_id = ? AND is_read = 0");
  query.addBindValue(userId);

  if (query.exec() && query.next()) {
    return query.value(0).toInt();
  }

  return 0;
}

bool NotificationRepository::markAsRead(int id) {
  QSqlQuery query(database());
  query.prepare("UPDATE notifications SET is_read = 1 WHERE id = ?");
  query.addBindValue(id);

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Mark as read failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

bool NotificationRepository::markAllAsReadForUser(int userId) {
  QSqlQuery query(database());
  query.prepare(
      "UPDATE notifications SET is_read = 1 WHERE user_id = ? AND is_read = 0");
  query.addBindValue(userId);

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Mark all as read failed:"
               << query.lastError().text();
    return false;
  }

  return true;
}

bool NotificationRepository::deleteOlderThan(int days) {
  QSqlQuery query(database());
  query.prepare(R"(
        DELETE FROM notifications
        WHERE created_at < datetime('now', ? || ' days')
    )");
  query.addBindValue(-days);

  if (!query.exec()) {
    qWarning() << "[NotificationRepository] Delete old notifications failed:"
               << query.lastError().text();
    return false;
  }

  int deleted = query.numRowsAffected();
  if (deleted > 0) {
    qDebug() << "[NotificationRepository] Deleted" << deleted
             << "old notifications";
  }

  return true;
}

bool NotificationRepository::deleteAllForUser(int userId) {
  QSqlQuery query(database());
  query.prepare("DELETE FROM notifications WHERE user_id = ?");
  query.addBindValue(userId);

  return query.exec();
}

Notification NotificationRepository::mapToNotification(const QSqlQuery &query) {
  Notification notif;
  notif.setId(query.value("id").toInt());
  notif.setUserId(query.value("user_id").toInt());
  notif.setTitle(query.value("title").toString());
  notif.setMessage(query.value("message").toString());
  notif.setType(Notification::typeFromString(query.value("type").toString()));
  notif.setRelatedEntityType(query.value("related_entity_type").toString());
  notif.setRelatedEntityId(query.value("related_entity_id").toInt());
  notif.setRead(query.value("is_read").toBool());
  notif.setCreatedAt(query.value("created_at").toDateTime());
  return notif;
}
