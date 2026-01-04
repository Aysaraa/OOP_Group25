/**
 * @file adoptionapplication.cpp
 * @brief Implementation of the AdoptionApplication class.
 */

#include "adoptionapplication.h"

AdoptionApplication::AdoptionApplication()
    : m_id(-1), m_animalId(-1), m_applicantId(-1), m_reviewedBy(-1),
      m_status(Status::Pending) {
  m_appliedAt = QDateTime::currentDateTime();
  m_createdAt = QDateTime::currentDateTime();
}

AdoptionApplication::AdoptionApplication(int id, int animalId, int applicantId)
    : m_id(id), m_animalId(animalId), m_applicantId(applicantId),
      m_reviewedBy(-1), m_status(Status::Pending) {
  m_appliedAt = QDateTime::currentDateTime();
  m_createdAt = QDateTime::currentDateTime();
}

QString AdoptionApplication::getStatusString() const {
  return statusToString(m_status);
}

AdoptionApplication::Status
AdoptionApplication::statusFromString(const QString &str) {
  if (str == "pending")
    return Status::Pending;
  if (str == "under_review")
    return Status::UnderReview;
  if (str == "approved")
    return Status::Approved;
  if (str == "rejected")
    return Status::Rejected;
  if (str == "withdrawn")
    return Status::Withdrawn;
  return Status::Pending;
}

QString AdoptionApplication::statusToString(Status status) {
  switch (status) {
  case Status::Pending:
    return "pending";
  case Status::UnderReview:
    return "under_review";
  case Status::Approved:
    return "approved";
  case Status::Rejected:
    return "rejected";
  case Status::Withdrawn:
    return "withdrawn";
  }
  return "pending";
}

void AdoptionApplication::submit() {
  m_status = Status::Pending;
  m_appliedAt = QDateTime::currentDateTime();
}

void AdoptionApplication::setStatusWithReview(Status status, int reviewerId) {
  m_status = status;
  m_reviewedBy = reviewerId;
  m_reviewedAt = QDateTime::currentDateTime();
}

QString AdoptionApplication::getInfo() const {
  return QString("Application #%1 for Animal #%2 - Status: %3")
      .arg(m_id)
      .arg(m_animalId)
      .arg(getStatusString());
}
