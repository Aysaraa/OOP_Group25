/**
 * @file appointment.cpp
 * @brief Implementation of the Appointment class.
 */

#include "appointment.h"

Appointment::Appointment()
    : m_id(-1), m_animalId(-1), m_vetId(-1), m_caretakerId(-1),
      m_appointmentType(AppointmentType::Checkup), m_durationMinutes(30),
      m_status(Status::Scheduled) {}

Appointment::Appointment(int id, int animalId, int vetId)
    : m_id(id), m_animalId(animalId), m_vetId(vetId), m_caretakerId(-1),
      m_appointmentType(AppointmentType::Checkup), m_durationMinutes(30),
      m_status(Status::Scheduled) {}

QString Appointment::getAppointmentTypeString() const {
  return appointmentTypeToString(m_appointmentType);
}

QString Appointment::getStatusString() const {
  return statusToString(m_status);
}

Appointment::AppointmentType
Appointment::appointmentTypeFromString(const QString &str) {
  if (str == "checkup")
    return AppointmentType::Checkup;
  if (str == "vaccination")
    return AppointmentType::Vaccination;
  if (str == "neutering")
    return AppointmentType::Neutering;
  if (str == "treatment")
    return AppointmentType::Treatment;
  if (str == "surgery")
    return AppointmentType::Surgery;
  if (str == "followup")
    return AppointmentType::Followup;
  return AppointmentType::Checkup;
}

QString Appointment::appointmentTypeToString(AppointmentType type) {
  switch (type) {
  case AppointmentType::Checkup:
    return "checkup";
  case AppointmentType::Vaccination:
    return "vaccination";
  case AppointmentType::Neutering:
    return "neutering";
  case AppointmentType::Treatment:
    return "treatment";
  case AppointmentType::Surgery:
    return "surgery";
  case AppointmentType::Followup:
    return "followup";
  }
  return "checkup";
}

Appointment::Status Appointment::statusFromString(const QString &str) {
  if (str == "scheduled")
    return Status::Scheduled;
  if (str == "confirmed")
    return Status::Confirmed;
  if (str == "completed")
    return Status::Completed;
  if (str == "cancelled")
    return Status::Cancelled;
  if (str == "no_show")
    return Status::NoShow;
  return Status::Scheduled;
}

QString Appointment::statusToString(Status status) {
  switch (status) {
  case Status::Scheduled:
    return "scheduled";
  case Status::Confirmed:
    return "confirmed";
  case Status::Completed:
    return "completed";
  case Status::Cancelled:
    return "cancelled";
  case Status::NoShow:
    return "no_show";
  }
  return "scheduled";
}

void Appointment::schedule(int animalId, int vetId) {
  m_animalId = animalId;
  m_vetId = vetId;
  m_status = Status::Scheduled;
  m_createdAt = QDateTime::currentDateTime();
}

void Appointment::reschedule(const QDateTime &newTime) {
  m_scheduledTime = newTime;
  m_updatedAt = QDateTime::currentDateTime();
}

void Appointment::cancel() {
  m_status = Status::Cancelled;
  m_updatedAt = QDateTime::currentDateTime();
}
