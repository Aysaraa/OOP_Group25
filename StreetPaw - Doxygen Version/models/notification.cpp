/**
 * @file notification.cpp
 * @brief Implementation of the Notification class.
 */

#include "notification.h"

Notification::Notification()
    : m_id(-1), m_userId(-1), m_type(Type::Info), m_relatedEntityId(-1),
      m_isRead(false) {
  m_createdAt = QDateTime::currentDateTime();
}

Notification::Notification(int id, int userId, const QString &title,
                           const QString &message)
    : m_id(id), m_userId(userId), m_title(title), m_message(message),
      m_type(Type::Info), m_relatedEntityId(-1), m_isRead(false) {
  m_createdAt = QDateTime::currentDateTime();
}

QString Notification::getTypeString() const { return typeToString(m_type); }

Notification::Type Notification::typeFromString(const QString &str) {
  if (str == "info")
    return Type::Info;
  if (str == "warning")
    return Type::Warning;
  if (str == "success")
    return Type::Success;
  if (str == "error")
    return Type::Error;
  if (str == "reminder")
    return Type::Reminder;
  if (str == "emergency")
    return Type::Emergency;
  return Type::Info;
}

QString Notification::typeToString(Type type) {
  switch (type) {
  case Type::Info:
    return "info";
  case Type::Warning:
    return "warning";
  case Type::Success:
    return "success";
  case Type::Error:
    return "error";
  case Type::Reminder:
    return "reminder";
  case Type::Emergency:
    return "emergency";
  }
  return "info";
}

void Notification::markAsRead() { m_isRead = true; }

QString Notification::getText() const {
  return QString("[%1] %2: %3").arg(getTypeString(), m_title, m_message);
}
