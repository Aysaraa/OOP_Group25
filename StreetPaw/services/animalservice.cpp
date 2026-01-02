#include "animalservice.h"
#include "animalrepository.h"
#include <QDebug>

AnimalService& AnimalService::instance()
{
    static AnimalService instance;
    return instance;
}

int AnimalService::addAnimal(const Animal& animal)
{
    int id = AnimalRepository::instance().create(animal);
    if (id > 0) {
        qDebug() << "[AnimalService] Animal added with ID:" << id;
    }
    return id;
}

bool AnimalService::updateAnimal(const Animal& animal)
{
    bool success = AnimalRepository::instance().update(animal);
    if (success) {
        qDebug() << "[AnimalService] Animal updated:" << animal.getId();
    }
    return success;
}

bool AnimalService::removeAnimal(int id)
{
    bool success = AnimalRepository::instance().remove(id);
    if (success) {
        qDebug() << "[AnimalService] Animal removed:" << id;
    }
    return success;
}

bool AnimalService::deleteAnimal(int id)
{
    return removeAnimal(id);
}

std::optional<Animal> AnimalService::getAnimalById(int id)
{
    return AnimalRepository::instance().findById(id);
}

std::optional<Animal> AnimalService::getAnimal(int id)
{
    return getAnimalById(id);
}

QList<Animal> AnimalService::getAllAnimals()
{
    return AnimalRepository::instance().findAll();
}

QList<Animal> AnimalService::getAnimalsBySpecies(int speciesId)
{
    return AnimalRepository::instance().findBySpecies(speciesId);
}

QList<Animal> AnimalService::getAnimalsByStatus(Animal::Status status)
{
    return AnimalRepository::instance().findByStatus(status);
}

QList<Animal> AnimalService::getAdoptableAnimals()
{
    return AnimalRepository::instance().findAdoptable();
}

QList<Animal> AnimalService::searchAnimals(const QString& keyword)
{
    return AnimalRepository::instance().findByLocation(keyword);
}

bool AnimalService::markAsHealthy(int animalId)
{
    auto animalOpt = AnimalRepository::instance().findById(animalId);
    if (!animalOpt.has_value()) return false;

    Animal animal = animalOpt.value();
    animal.setStatus(Animal::Status::Healthy);
    return AnimalRepository::instance().update(animal);
}

bool AnimalService::markAsAdopted(int animalId)
{
    auto animalOpt = AnimalRepository::instance().findById(animalId);
    if (!animalOpt.has_value()) return false;

    Animal animal = animalOpt.value();
    animal.setStatus(Animal::Status::Adopted);
    animal.setAdoptable(false);
    return AnimalRepository::instance().update(animal);
}

bool AnimalService::markAsNeutered(int animalId)
{
    auto animalOpt = AnimalRepository::instance().findById(animalId);
    if (!animalOpt.has_value()) return false;

    Animal animal = animalOpt.value();
    animal.setStatus(Animal::Status::Neutered);
    animal.setNeutered(true);
    return AnimalRepository::instance().update(animal);
}

bool AnimalService::markAsAdoptable(int animalId, bool adoptable)
{
    auto animalOpt = AnimalRepository::instance().findById(animalId);
    if (!animalOpt.has_value()) return false;

    Animal animal = animalOpt.value();
    animal.setAdoptable(adoptable);
    return AnimalRepository::instance().update(animal);
}

int AnimalService::getTotalCount()
{
    return AnimalRepository::instance().count();
}

int AnimalService::getCountByStatus(Animal::Status status)
{
    return AnimalRepository::instance().countByStatus(status);
}

int AnimalService::getCatCount()
{
    return AnimalRepository::instance().findBySpecies(1).count();
}

int AnimalService::getDogCount()
{
    return AnimalRepository::instance().findBySpecies(2).count();
}

int AnimalService::getAdoptableCount()
{
    return AnimalRepository::instance().findAdoptable().count();
}
