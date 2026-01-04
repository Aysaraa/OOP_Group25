#ifndef ANIMALCONTROLLER_H
#define ANIMALCONTROLLER_H

#include "animal.h"
#include "animalservice.h"
#include <QList>
#include <QObject>

/**
 * @brief Controller for managing animal data.
 *
 * Interfaces between the UI and the AnimalService to handle animal
 * management operations.
 */
class AnimalController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AnimalController.
   * @param parent The parent QObject (optional).
   */
  explicit AnimalController(QObject *parent = nullptr);
  ~AnimalController() = default;

  // CRUD Operations
  /**
   * @brief Adds a new animal.
   * @param animal The animal details.
   * @return The ID of the added animal.
   */
  int addAnimal(const Animal &animal);
  bool updateAnimal(const Animal &animal);
  bool removeAnimal(int id);

  // Query Operations
  /**
   * @brief Retrieves all animals.
   * @return List of all animals.
   */
  QList<Animal> getAllAnimals();
  QList<Animal> getAnimalsBySpecies(int speciesId);
  QList<Animal> getAnimalsByStatus(Animal::Status status);
  QList<Animal> getAdoptableAnimals();
  QList<Animal> searchAnimals(const QString &keyword);
  std::optional<Animal> getAnimalById(int id);

  // Status Operations
  /**
   * @brief Marks an animal as healthy.
   * @param animalId The animal ID.
   * @return True if successful.
   */
  bool markAsHealthy(int animalId);
  bool markAsNeutered(int animalId);
  bool markAsAdoptable(int animalId, bool adoptable);

signals:
  // Signals to notify views
  /**
   * @brief Emitted when an animal is added.
   * @param animalId The new animal's ID.
   */
  void animalAdded(int animalId);
  void animalUpdated(int animalId);
  void animalRemoved(int animalId);
  void dataChanged();

private:
  AnimalService &m_service;
};

#endif // ANIMALCONTROLLER_H
