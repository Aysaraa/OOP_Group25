#ifndef ADOPTIONREPOSITORY_H
#define ADOPTIONREPOSITORY_H

#include "adoptionapplication.h"
#include "baserepository.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing AdoptionApplication data.
 *
 * Handles CRUD operations and queries related to adoption applications.
 */
class AdoptionRepository : public BaseRepository {
public:
  /**
   * @brief Gets the singleton instance of AdoptionRepository.
   * @return Reference to the singleton instance.
   */
  static AdoptionRepository &instance();

  // CRUD
  /**
   * @brief Creates a new adoption application in the database.
   * @param application The application data to insert.
   * @return The ID of the newly created application, or -1 on failure.
   */
  int create(const AdoptionApplication &application);
  bool update(const AdoptionApplication &application);
  bool remove(int id);
  std::optional<AdoptionApplication> findById(int id);
  QList<AdoptionApplication> findAll();

  // Queries
  QList<AdoptionApplication> findByAnimalId(int animalId);
  QList<AdoptionApplication> findByApplicantId(int applicantId);
  QList<AdoptionApplication> findByStatus(AdoptionApplication::Status status);
  QList<AdoptionApplication> findPending();
  int countByStatus(AdoptionApplication::Status status);
  bool hasActiveApplication(int animalId, int applicantId);

private:
  AdoptionRepository() = default;
  AdoptionApplication mapToApplication(const QSqlQuery &query);
};

#endif // ADOPTIONREPOSITORY_H
