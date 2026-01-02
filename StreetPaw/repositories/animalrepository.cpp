#include "animalrepository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

AnimalRepository& AnimalRepository::instance()
{
    static AnimalRepository instance;
    return instance;
}

int AnimalRepository::create(const Animal& animal)
{
    QSqlQuery query(database());
    query.prepare(R"(
        INSERT INTO animals
        (name, species_id, breed, age_estimate, gender, color, location,
         latitude, longitude, status, description, photo, is_neutered,
         is_vaccinated, is_adoptable, reported_by)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");

    query.addBindValue(animal.getName());
    query.addBindValue(animal.getSpeciesId());
    query.addBindValue(animal.getBreed());
    query.addBindValue(animal.getAgeEstimate());
    query.addBindValue(animal.getGender());
    query.addBindValue(animal.getColor());
    query.addBindValue(animal.getLocation());
    query.addBindValue(animal.getLatitude());
    query.addBindValue(animal.getLongitude());
    query.addBindValue(Animal::statusToString(animal.getStatus()));
    query.addBindValue(animal.getDescription());
    query.addBindValue(animal.getPhoto());
    query.addBindValue(animal.isNeutered() ? 1 : 0);
    query.addBindValue(animal.isVaccinated() ? 1 : 0);
    query.addBindValue(animal.isAdoptable() ? 1 : 0);
    query.addBindValue(animal.getReportedBy());

    if (!query.exec()) {
        qWarning() << "[AnimalRepository] Create failed:" << query.lastError().text();
        return -1;
    }

    int newId = query.lastInsertId().toInt();
    qDebug() << "[AnimalRepository] Created animal ID:" << newId;
    return newId;
}

bool AnimalRepository::update(const Animal& animal)
{
    QSqlQuery query(database());
    query.prepare(R"(
        UPDATE animals SET
            name = ?,
            species_id = ?,
            breed = ?,
            age_estimate = ?,
            gender = ?,
            color = ?,
            location = ?,
            latitude = ?,
            longitude = ?,
            status = ?,
            description = ?,
            photo = ?,
            is_neutered = ?,
            is_vaccinated = ?,
            is_adoptable = ?,
            updated_at = CURRENT_TIMESTAMP
        WHERE id = ?
    )");

    query.addBindValue(animal.getName());
    query.addBindValue(animal.getSpeciesId());
    query.addBindValue(animal.getBreed());
    query.addBindValue(animal.getAgeEstimate());
    query.addBindValue(animal.getGender());
    query.addBindValue(animal.getColor());
    query.addBindValue(animal.getLocation());
    query.addBindValue(animal.getLatitude());
    query.addBindValue(animal.getLongitude());
    query.addBindValue(Animal::statusToString(animal.getStatus()));
    query.addBindValue(animal.getDescription());
    query.addBindValue(animal.getPhoto());
    query.addBindValue(animal.isNeutered() ? 1 : 0);
    query.addBindValue(animal.isVaccinated() ? 1 : 0);
    query.addBindValue(animal.isAdoptable() ? 1 : 0);
    query.addBindValue(animal.getId());

    if (!query.exec()) {
        qWarning() << "[AnimalRepository] Update failed:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool AnimalRepository::remove(int id)
{
    QSqlQuery query(database());
    query.prepare("DELETE FROM animals WHERE id = ?");
    query.addBindValue(id);

    if (!query.exec()) {
        qWarning() << "[AnimalRepository] Remove failed:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

std::optional<Animal> AnimalRepository::findById(int id)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return mapToAnimal(query);
    }

    return std::nullopt;
}

QList<Animal> AnimalRepository::findAll()
{
    QList<Animal> animals;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals ORDER BY created_at DESC");

    if (query.exec()) {
        while (query.next()) {
            animals.append(mapToAnimal(query));
        }
    }

    return animals;
}

QList<Animal> AnimalRepository::findBySpecies(int speciesId)
{
    QList<Animal> animals;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals WHERE species_id = ? ORDER BY created_at DESC");
    query.addBindValue(speciesId);

    if (query.exec()) {
        while (query.next()) {
            animals.append(mapToAnimal(query));
        }
    }

    return animals;
}

QList<Animal> AnimalRepository::findByStatus(Animal::Status status)
{
    QList<Animal> animals;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals WHERE status = ? ORDER BY created_at DESC");
    query.addBindValue(Animal::statusToString(status));

    if (query.exec()) {
        while (query.next()) {
            animals.append(mapToAnimal(query));
        }
    }

    return animals;
}

QList<Animal> AnimalRepository::findAdoptable()
{
    QList<Animal> animals;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals WHERE is_adoptable = 1 AND status != 'adopted' ORDER BY created_at DESC");

    if (query.exec()) {
        while (query.next()) {
            animals.append(mapToAnimal(query));
        }
    }

    return animals;
}

QList<Animal> AnimalRepository::findByLocation(const QString& location)
{
    QList<Animal> animals;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM animals WHERE location LIKE ? ORDER BY created_at DESC");
    query.addBindValue("%" + location + "%");

    if (query.exec()) {
        while (query.next()) {
            animals.append(mapToAnimal(query));
        }
    }

    return animals;
}

int AnimalRepository::count()
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM animals");

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return 0;
}

int AnimalRepository::countByStatus(Animal::Status status)
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM animals WHERE status = ?");
    query.addBindValue(Animal::statusToString(status));

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return 0;
}

Animal AnimalRepository::mapToAnimal(const QSqlQuery& query)
{
    Animal animal;
    animal.setId(query.value("id").toInt());
    animal.setName(query.value("name").toString());
    animal.setSpeciesId(query.value("species_id").toInt());
    animal.setBreed(query.value("breed").toString());
    animal.setAgeEstimate(query.value("age_estimate").toString());
    animal.setGender(query.value("gender").toString());
    animal.setColor(query.value("color").toString());
    animal.setLocation(query.value("location").toString());
    animal.setLatitude(query.value("latitude").toDouble());
    animal.setLongitude(query.value("longitude").toDouble());
    animal.setStatus(Animal::statusFromString(query.value("status").toString()));
    animal.setDescription(query.value("description").toString());
    animal.setPhoto(query.value("photo").toString());
    animal.setNeutered(query.value("is_neutered").toBool());
    animal.setVaccinated(query.value("is_vaccinated").toBool());
    animal.setAdoptable(query.value("is_adoptable").toBool());
    animal.setReportedBy(query.value("reported_by").toInt());
    animal.setCreatedAt(query.value("created_at").toDateTime());
    animal.setUpdatedAt(query.value("updated_at").toDateTime());
    return animal;
}
