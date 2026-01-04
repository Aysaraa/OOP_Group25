/**
 * @file animalcontroller.cpp
 * @brief Implementation of the AnimalController class.
 */

#include "animalcontroller.h"
#include <QDebug>

AnimalController::AnimalController(QObject *parent)
    : QObject(parent), m_service(AnimalService::instance()) {}

int AnimalController::addAnimal(const Animal &animal) {
  int id = m_service.addAnimal(animal);
  if (id > 0) {
    emit animalAdded(id);
    emit dataChanged();
    qInfo() << "[AnimalController] Animal added, ID:" << id;
  }
  return id;
}

bool AnimalController::updateAnimal(const Animal &animal) {
  bool success = m_service.updateAnimal(animal);
  if (success) {
    emit animalUpdated(animal.getId());
    emit dataChanged();
    qInfo() << "[AnimalController] Animal updated, ID:" << animal.getId();
  }
  return success;
}

bool AnimalController::removeAnimal(int id) {
  bool success = m_service.deleteAnimal(id);
  if (success) {
    emit animalRemoved(id);
    emit dataChanged();
    qInfo() << "[AnimalController] Animal removed, ID:" << id;
  }
  return success;
}

QList<Animal> AnimalController::getAllAnimals() {
  return m_service.getAllAnimals();
}

QList<Animal> AnimalController::getAnimalsBySpecies(int speciesId) {
  return m_service.getAnimalsBySpecies(speciesId);
}

QList<Animal> AnimalController::getAnimalsByStatus(Animal::Status status) {
  return m_service.getAnimalsByStatus(status);
}

QList<Animal> AnimalController::getAdoptableAnimals() {
  return m_service.getAdoptableAnimals();
}

QList<Animal> AnimalController::searchAnimals(const QString &keyword) {
  return m_service.searchAnimals(keyword);
}

std::optional<Animal> AnimalController::getAnimalById(int id) {
  return m_service.getAnimal(id);
}

bool AnimalController::markAsHealthy(int animalId) {
  bool success = m_service.markAsHealthy(animalId);
  if (success)
    emit dataChanged();
  return success;
}

bool AnimalController::markAsNeutered(int animalId) {
  bool success = m_service.markAsNeutered(animalId);
  if (success)
    emit dataChanged();
  return success;
}

bool AnimalController::markAsAdoptable(int animalId, bool adoptable) {
  bool success = m_service.markAsAdoptable(animalId, adoptable);
  if (success)
    emit dataChanged();
  return success;
}
