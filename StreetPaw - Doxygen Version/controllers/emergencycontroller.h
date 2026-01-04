#ifndef EMERGENCYCONTROLLER_H
#define EMERGENCYCONTROLLER_H

#include "emergencycase.h"
#include "emergencyservice.h"
#include <QList>
#include <QObject>

/**
 * @brief Controller for managing emergency cases.
 *
 * Interfaces between the UI and EmergencyService for reporting and managing
 * emergencies.
 */
class EmergencyController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the EmergencyController.
   * @param parent The parent QObject (optional).
   */
  explicit EmergencyController(QObject *parent = nullptr);
  ~EmergencyController() = default;

  // CRUD Operations
  /**
   * @brief Creates a new emergency case.
   * @param emergency The emergency details.
   * @return The ID of the created case.
   */
  int createEmergency(const EmergencyCase &emergency);
  bool updateEmergency(const EmergencyCase &emergency);
  bool removeEmergency(int id);

  // Query Operations
  /**
   * @brief Retrieve all emergency cases.
   * @return List of all emergencies.
   */
  QList<EmergencyCase> getAllEmergencies();
  QList<EmergencyCase> getOpenEmergencies();
  QList<EmergencyCase> getCriticalEmergencies();
  QList<EmergencyCase> getEmergenciesByVet(int vetId);
  std::optional<EmergencyCase> getEmergencyById(int id);

  // Workflow Operations
  /**
   * @brief Assigns a vet to an emergency.
   * @param caseId The emergency ID.
   * @param vetId The vet's user ID.
   * @return True if successful.
   */
  bool assignVet(int caseId, int vetId);
  bool startProgress(int caseId);
  bool resolveCase(int caseId, const QString &notes);
  bool closeCase(int caseId, const QString &notes);

  // Quick Report
  /**
   * @brief Creates a quick emergency report.
   * @param title Attributes of the report.
   * @param description Brief description.
   * @param location Location string.
   * @param reporterId ID of the reporter.
   * @param severity Severity level.
   * @return ID of the created case.
   */
  int quickReport(
      const QString &title, const QString &description, const QString &location,
      int reporterId,
      EmergencyCase::Severity severity = EmergencyCase::Severity::Medium);

  // Statistics
  int getOpenCount();
  int getCriticalCount();

signals:
  /**
   * @brief Emitted when a new emergency is created.
   * @param caseId The new case ID.
   */
  void emergencyCreated(int caseId);
  void emergencyUpdated(int caseId);
  void emergencyRemoved(int caseId);
  void vetAssigned(int caseId, int vetId);
  void caseClosed(int caseId);
  void dataChanged();

private:
  EmergencyService &m_service;
};

#endif // EMERGENCYCONTROLLER_H
