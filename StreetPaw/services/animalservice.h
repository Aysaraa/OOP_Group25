#ifndef ANIMALSERVICE_H
#define ANIMALSERVICE_H

#include "animal.h"
#include <QList>
#include <optional>

class AnimalService
{
public:
    static AnimalService& instance();

    // CRUD
    int addAnimal(const Animal& animal);
    bool updateAnimal(const Animal& animal);
    bool removeAnimal(int id);
    bool deleteAnimal(int id);
    std::optional<Animal> getAnimalById(int id);
    std::optional<Animal> getAnimal(int id);
    QList<Animal> getAllAnimals();

    // Queries
    QList<Animal> getAnimalsBySpecies(int speciesId);
    QList<Animal> getAnimalsByStatus(Animal::Status status);
    QList<Animal> getAdoptableAnimals();
    QList<Animal> searchAnimals(const QString& keyword);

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
