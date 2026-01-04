#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents a notification sent to a user.
 *
 * Notifications can be alerts, reminders, or general information regarding
 * animals, feeding spots, or other activities.
 */
class Notification {
public:
  /**
   * @brief The type/category of the notification.
   */
  enum class Type {
    Info,     ///< General information.
    Warning,  ///< Warning alert.
    Success,  ///< Success message.
    Error,    ///< Error alert.
    Reminder, ///< Reminder for a task.
    Emergency ///< Emergency alert.
  };

  /** @brief Default constructor. */
  Notification();
  /**
   * @brief Constructs a notification.
   * @param id The notification ID.
   * @param userId The recipient ID.
   * @param title The notification title.
   * @param message The notification message content.
   */
  Notification(int id, int userId, const QString &title,
               const QString &message);

  // Getters
  int getId() const { return m_id; }
  int getUserId() const { return m_userId; }
  QString getTitle() const { return m_title; }
  QString getMessage() const { return m_message; }
  Type getType() const { return m_type; }
  QString getTypeString() const;
  QString getRelatedEntityType() const { return m_relatedEntityType; }
  int getRelatedEntityId() const { return m_relatedEntityId; }
  bool isRead() const { return m_isRead; }
  QDateTime getCreatedAt() const { return m_createdAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setUserId(int id) { m_userId = id; }
  void setTitle(const QString &title) { m_title = title; }
  void setMessage(const QString &message) { m_message = message; }
  void setType(Type type) { m_type = type; }
  void setRelatedEntityType(const QString &type) { m_relatedEntityType = type; }
  void setRelatedEntityId(int id) { m_relatedEntityId = id; }
  void setRead(bool read) { m_isRead = read; }
  void setCreatedAt(const QDateTime &dt) { m_createdAt = dt; }

  // Utility
  static Type typeFromString(const QString &str);
  static QString typeToString(Type type);
  void markAsRead();
  QString getText() const;

private:
  int m_id;
  int m_userId;
  QString m_title;
  QString m_message;
  Type m_type;
  QString m_relatedEntityType;
  int m_relatedEntityId;
  bool m_isRead;
  QDateTime m_createdAt;
};

#endif // NOTIFICATION_H
