#ifndef EMERGENCYSERVICE_H
#define EMERGENCYSERVICE_H

#include "emergencycase.h"
#include <QList>
#include <QString>
#include <optional>

/**
 * @brief Service class for handling emergency cases.
 *
 * Managing the lifecycle of emergency reports, from creation to resolution,
 * including assignment to veterinarians.
 */
class EmergencyService {
public:
  /**
   * @brief Gets the singleton instance of EmergencyService.
   * @return Reference to the singleton instance.
   */
  static EmergencyService &instance();

  // CRUD
  /**
   * @brief Creates a new emergency case.
   * @param emergencyCase The emergency case details.
   * @return The ID of the created case.
   */
  int createEmergency(const EmergencyCase &emergencyCase);
  bool updateEmergency(const EmergencyCase &emergencyCase);
  bool deleteEmergency(int id);

  // Queries
  /**
   * @brief Retrieves a specific emergency case.
   * @param id The ID of the case.
   * @return An optional containing the EmergencyCase if found.
   */
  std::optional<EmergencyCase> getEmergency(int id);
  QList<EmergencyCase> getAllEmergencies();
  QList<EmergencyCase> getOpenEmergencies();
  QList<EmergencyCase> getEmergenciesByStatus(EmergencyCase::Status status);
  QList<EmergencyCase> getEmergenciesByVet(int vetId);
  QList<EmergencyCase> getEmergenciesByReporter(int reporterId);
  QList<EmergencyCase> getCriticalEmergencies();

  // Actions
  /**
   * @brief Assigns a veterinarian to an emergency case.
   * @param caseId The ID of the emergency case.
   * @param vetId The ID of the veterinarian.
   * @return True if assignment is successful, false otherwise.
   */
  bool assignVet(int caseId, int vetId);
  bool startProgress(int caseId);
  bool resolveCase(int caseId, const QString &notes);
  bool closeCase(int caseId, const QString &notes);

  // Quick Report
  /**
   * @brief Quickly reports an emergency with minimal details.
   * @param title The title of the report.
   * @param description A brief description.
   * @param location The location of the emergency.
   * @param reporterId The ID of the user reporting.
   * @param severity The severity level (default: Medium).
   * @return The ID of the created case.
   */
  int quickReport(
      const QString &title, const QString &description, const QString &location,
      int reporterId,
      EmergencyCase::Severity severity = EmergencyCase::Severity::Medium);

  // Statistics
  int getOpenCount();
  int getCriticalCount();
  int getTotalCount();
  int getResolvedTodayCount();

private:
  EmergencyService() = default;
  ~EmergencyService() = default;
  EmergencyService(const EmergencyService &) = delete;
  EmergencyService &operator=(const EmergencyService &) = delete;
};

#endif // EMERGENCYSERVICE_H
