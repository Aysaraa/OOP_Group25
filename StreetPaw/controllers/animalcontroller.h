#ifndef ANIMALCONTROLLER_H
#define ANIMALCONTROLLER_H

#include <QObject>
#include <QList>
#include "animal.h"
#include "animalservice.h"

class AnimalController : public QObject
{
    Q_OBJECT

public:
    explicit AnimalController(QObject *parent = nullptr);
    ~AnimalController() = default;

    // CRUD Operations
    int addAnimal(const Animal& animal);
    bool updateAnimal(const Animal& animal);
    bool removeAnimal(int id);

    // Query Operations
    QList<Animal> getAllAnimals();
    QList<Animal> getAnimalsBySpecies(int speciesId);
    QList<Animal> getAnimalsByStatus(Animal::Status status);
    QList<Animal> getAdoptableAnimals();
    QList<Animal> searchAnimals(const QString& keyword);
    std::optional<Animal> getAnimalById(int id);

    // Status Operations
    bool markAsHealthy(int animalId);
    bool markAsNeutered(int animalId);
    bool markAsAdoptable(int animalId, bool adoptable);

signals:
    // Signals to notify views
    void animalAdded(int animalId);
    void animalUpdated(int animalId);
    void animalRemoved(int animalId);
    void dataChanged();

private:
    AnimalService& m_service;
};

#endif // ANIMALCONTROLLER_H
