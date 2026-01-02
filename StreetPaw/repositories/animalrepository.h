#ifndef ANIMALREPOSITORY_H
#define ANIMALREPOSITORY_H

#include "baserepository.h"
#include "animal.h"
#include <QList>
#include <optional>

class AnimalRepository : public BaseRepository
{
public:
    static AnimalRepository& instance();

    // CRUD
    int create(const Animal& animal);
    bool update(const Animal& animal);
    bool remove(int id);
    std::optional<Animal> findById(int id);
    QList<Animal> findAll();

    // Queries
    QList<Animal> findBySpecies(int speciesId);
    QList<Animal> findByStatus(Animal::Status status);
    QList<Animal> findAdoptable();
    QList<Animal> findByLocation(const QString& location);

    // Stats
    int count();
    int countByStatus(Animal::Status status);

private:
    AnimalRepository() = default;
    Animal mapToAnimal(const QSqlQuery& query);
};

#endif // ANIMALREPOSITORY_H
