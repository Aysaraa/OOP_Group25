#ifndef ANIMALSERVICE_H
#define ANIMALSERVICE_H

#include "animal.h"
#include <QList>
#include <optional>

/**
 * @brief Service class for managing animal-related operations.
 *
 * Provides a high-level interface for adding, updating, and searching for
 * animals, as well as managing their status and statistics.
 */
class AnimalService {
public:
  /**
   * @brief Gets the singleton instance of AnimalService.
   * @return Reference to the singleton instance.
   */
  static AnimalService &instance();

  // CRUD
  /**
   * @brief Adds a new animal to the system.
   * @param animal The animal details.
   * @return The ID of the newly added animal.
   */
  int addAnimal(const Animal &animal);
  bool updateAnimal(const Animal &animal);
  bool removeAnimal(int id);
  bool deleteAnimal(int id);
  std::optional<Animal> getAnimalById(int id);
  std::optional<Animal> getAnimal(int id);
  /**
   * @brief Retrieves all animals in the system.
   * @return A list of all Animal objects.
   */
  QList<Animal> getAllAnimals();

  // Queries
  QList<Animal> getAnimalsBySpecies(int speciesId);
  QList<Animal> getAnimalsByStatus(Animal::Status status);
  QList<Animal> getAdoptableAnimals();
  /**
   * @brief Searches for animals based on a keyword.
   * @param keyword The search term (e.g., name, breed).
   * @return A list of animals matching the criteria.
   */
  QList<Animal> searchAnimals(const QString &keyword);

  // Status updates
  bool markAsHealthy(int animalId);
  bool markAsAdopted(int animalId);
  bool markAsNeutered(int animalId);
  bool markAsAdoptable(int animalId, bool adoptable);

  // Stats
  int getTotalCount();
  int getCountByStatus(Animal::Status status);
  int getCatCount();
  int getDogCount();
  int getAdoptableCount();

private:
  AnimalService() = default;
  ~AnimalService() = default;
};

#endif // ANIMALSERVICE_H
