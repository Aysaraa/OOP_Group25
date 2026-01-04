/**
 * @file emergencycase.cpp
 * @brief Implementation of the EmergencyCase class.
 */

#include "emergencycase.h"

EmergencyCase::EmergencyCase()
    : m_id(-1), m_animalId(-1), m_reporterId(-1), m_assignedVetId(-1),
      m_latitude(0.0), m_longitude(0.0), m_severity(Severity::Medium),
      m_status(Status::Open) {}

EmergencyCase::EmergencyCase(int id, const QString &title,
                             const QString &description)
    : m_id(id), m_animalId(-1), m_reporterId(-1), m_assignedVetId(-1),
      m_title(title), m_description(description), m_latitude(0.0),
      m_longitude(0.0), m_severity(Severity::Medium), m_status(Status::Open) {}

EmergencyCase::Severity EmergencyCase::severityFromString(const QString &str) {
  if (str == "low")
    return Severity::Low;
  if (str == "medium")
    return Severity::Medium;
  if (str == "high")
    return Severity::High;
  if (str == "critical")
    return Severity::Critical;
  return Severity::Medium;
}

QString EmergencyCase::severityToString(Severity sev) {
  switch (sev) {
  case Severity::Low:
    return "low";
  case Severity::Medium:
    return "medium";
  case Severity::High:
    return "high";
  case Severity::Critical:
    return "critical";
  }
  return "medium";
}

EmergencyCase::Status EmergencyCase::statusFromString(const QString &str) {
  if (str == "open")
    return Status::Open;
  if (str == "assigned")
    return Status::Assigned;
  if (str == "in_progress")
    return Status::InProgress;
  if (str == "resolved")
    return Status::Resolved;
  if (str == "closed")
    return Status::Closed;
  return Status::Open;
}

QString EmergencyCase::statusToString(Status status) {
  switch (status) {
  case Status::Open:
    return "open";
  case Status::Assigned:
    return "assigned";
  case Status::InProgress:
    return "in_progress";
  case Status::Resolved:
    return "resolved";
  case Status::Closed:
    return "closed";
  }
  return "open";
}

void EmergencyCase::open(const QString &description) {
  m_description = description;
  m_status = Status::Open;
  m_reportedAt = QDateTime::currentDateTime();
}

void EmergencyCase::assignVet(int vetId) {
  m_assignedVetId = vetId;
  m_status = Status::Assigned;
  m_assignedAt = QDateTime::currentDateTime();
}

void EmergencyCase::close() {
  m_status = Status::Closed;
  m_resolvedAt = QDateTime::currentDateTime();
}
