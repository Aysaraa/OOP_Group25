#ifndef EMERGENCYREPOSITORY_H
#define EMERGENCYREPOSITORY_H

#include "baserepository.h"
#include "emergencycase.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing EmergencyCase data.
 *
 * Handles database operations for emergency cases, including creation,
 * updates, and assignment logic.
 */
class EmergencyRepository : public BaseRepository {
public:
  /**
   * @brief Gets the singleton instance of EmergencyRepository.
   * @return Reference to the singleton instance.
   */
  static EmergencyRepository &instance();

  // CRUD
  /**
   * @brief Reports a new emergency case.
   * @param emergencyCase The details of the emergency.
   * @return The ID of the created case, or -1 on failure.
   */
  int create(const EmergencyCase &emergencyCase);
  bool update(const EmergencyCase &emergencyCase);
  bool remove(int id);
  std::optional<EmergencyCase> findById(int id);
  QList<EmergencyCase> findAll();

  // Queries
  /**
   * @brief Retrieves all emergency cases that are currently open.
   * @return A list of open EmergencyCase objects.
   */
  QList<EmergencyCase> findOpenCases();
  QList<EmergencyCase> findByStatus(EmergencyCase::Status status);
  QList<EmergencyCase> findBySeverity(EmergencyCase::Severity severity);
  QList<EmergencyCase> findByVet(int vetId);
  QList<EmergencyCase> findByReporter(int reporterId);

  // Actions
  bool assignVet(int caseId, int vetId);
  bool updateStatus(int caseId, EmergencyCase::Status status);

  // Stats
  int countAll();
  int countOpenCases();
  int countByStatus(EmergencyCase::Status status);

private:
  EmergencyRepository() = default;
  EmergencyCase mapToEmergencyCase(const QSqlQuery &query);
};

#endif // EMERGENCYREPOSITORY_H
