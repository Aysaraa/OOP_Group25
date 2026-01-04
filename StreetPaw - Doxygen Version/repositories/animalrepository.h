#ifndef ANIMALREPOSITORY_H
#define ANIMALREPOSITORY_H

#include "animal.h"
#include "baserepository.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing Animal data.
 *
 * Handles CRUD operations, queries, and specific lookups for animal records.
 */
class AnimalRepository : public BaseRepository {
public:
  /**
   * @brief Gets the singleton instance of AnimalRepository.
   * @return Reference to the singleton instance.
   */
  static AnimalRepository &instance();

  // CRUD
  /**
   * @brief Adds a new animal to the database.
   * @param animal The animal details.
   * @return The ID of the newly added animal, or -1 on failure.
   */
  int create(const Animal &animal);
  bool update(const Animal &animal);
  bool remove(int id);
  std::optional<Animal> findById(int id);
  QList<Animal> findAll();

  // Queries
  QList<Animal> findBySpecies(int speciesId);
  QList<Animal> findByStatus(Animal::Status status);
  QList<Animal> findAdoptable();
  QList<Animal> findByLocation(const QString &location);

  // Stats
  int count();
  int countByStatus(Animal::Status status);

private:
  AnimalRepository() = default;
  Animal mapToAnimal(const QSqlQuery &query);
};

#endif // ANIMALREPOSITORY_H
