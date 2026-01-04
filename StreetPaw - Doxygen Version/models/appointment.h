#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents a veterinary or care appointment.
 *
 * Tracks appointments for animals including checkups, vaccinations,
 * surgeries, and other treatments.
 */
class Appointment {
public:
  /**
   * @brief The type of appointment.
   */
  enum class AppointmentType {
    Checkup,     ///< General health checkup.
    Vaccination, ///< Vaccination appointment.
    Neutering,   ///< Neutering/Spaying surgery.
    Treatment,   ///< Medical treatment.
    Surgery,     ///< Surgical procedure.
    Followup     ///< Follow-up visit.
  };

  /**
   * @brief The status of the appointment.
   */
  enum class Status {
    Scheduled, ///< Appointment is scheduled.
    Confirmed, ///< Appointment is confirmed by the vet.
    Completed, ///< Appointment has been completed.
    Cancelled, ///< Appointment was cancelled.
    NoShow     ///< No one showed up for the appointment.
  };

  /** @brief Default constructor. */
  Appointment();
  /**
   * @brief Constructs an appointment with essential IDs.
   * @param id The appointment ID.
   * @param animalId The ID of the animal.
   * @param vetId The ID of the veterinarian.
   */
  Appointment(int id, int animalId, int vetId);

  // Getters
  int getId() const { return m_id; }
  int getAnimalId() const { return m_animalId; }
  int getVetId() const { return m_vetId; }
  int getCaretakerId() const { return m_caretakerId; }
  AppointmentType getAppointmentType() const { return m_appointmentType; }
  QString getAppointmentTypeString() const;
  QDateTime getScheduledTime() const { return m_scheduledTime; }
  int getDurationMinutes() const { return m_durationMinutes; }
  QString getLocation() const { return m_location; }
  QString getNotes() const { return m_notes; }
  Status getStatus() const { return m_status; }
  QString getStatusString() const;

  // Setters
  void setId(int id) { m_id = id; }
  void setAnimalId(int id) { m_animalId = id; }
  void setVetId(int id) { m_vetId = id; }
  void setCaretakerId(int id) { m_caretakerId = id; }
  void setAppointmentType(AppointmentType type) { m_appointmentType = type; }
  void setScheduledTime(const QDateTime &time) { m_scheduledTime = time; }
  void setDurationMinutes(int duration) { m_durationMinutes = duration; }
  void setLocation(const QString &location) { m_location = location; }
  void setNotes(const QString &notes) { m_notes = notes; }
  void setStatus(Status status) { m_status = status; }

  // Utility
  static AppointmentType appointmentTypeFromString(const QString &str);
  static QString appointmentTypeToString(AppointmentType type);
  static Status statusFromString(const QString &str);
  static QString statusToString(Status status);

  void schedule(int animalId, int vetId);
  void reschedule(const QDateTime &newTime);
  void cancel();

private:
  int m_id;
  int m_animalId;
  int m_vetId;
  int m_caretakerId;
  AppointmentType m_appointmentType;
  QDateTime m_scheduledTime;
  int m_durationMinutes;
  QString m_location;
  QString m_notes;
  Status m_status;
  QDateTime m_createdAt;
  QDateTime m_updatedAt;
};

#endif // APPOINTMENT_H
