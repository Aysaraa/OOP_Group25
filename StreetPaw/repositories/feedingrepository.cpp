#include "feedingrepository.h"
#include <QSqlQuery>
#include <QVariant>
#include <QDate>

int FeedingRepository::saveSpot(const FeedingSpot& spot)
{
    QSqlQuery query(database());
    query.prepare(R"(
        INSERT INTO feeding_spots (name, location, latitude, longitude, description,
                                   photo, capacity, caretaker_id, is_active)
        VALUES (:name, :location, :lat, :lng, :description,
                :photo, :capacity, :caretaker_id, :active)
    )");
    query.bindValue(":name", spot.getName());
    query.bindValue(":location", spot.getLocation());
    query.bindValue(":lat", spot.getLatitude());
    query.bindValue(":lng", spot.getLongitude());
    query.bindValue(":description", spot.getDescription());
    query.bindValue(":photo", spot.getPhoto());
    query.bindValue(":capacity", spot.getCapacity());
    query.bindValue(":caretaker_id", spot.getCaretakerId());
    query.bindValue(":active", spot.isActive() ? 1 : 0);

    if (executeQuery(query)) {
        return query.lastInsertId().toInt();
    }
    return -1;
}

bool FeedingRepository::updateSpot(const FeedingSpot& spot)
{
    QSqlQuery query(database());
    query.prepare(R"(
        UPDATE feeding_spots SET
            name = :name, location = :location, latitude = :lat, longitude = :lng,
            description = :description, photo = :photo, capacity = :capacity,
            is_active = :active, updated_at = CURRENT_TIMESTAMP
        WHERE id = :id
    )");
    query.bindValue(":id", spot.getId());
    query.bindValue(":name", spot.getName());
    query.bindValue(":location", spot.getLocation());
    query.bindValue(":lat", spot.getLatitude());
    query.bindValue(":lng", spot.getLongitude());
    query.bindValue(":description", spot.getDescription());
    query.bindValue(":photo", spot.getPhoto());
    query.bindValue(":capacity", spot.getCapacity());
    query.bindValue(":active", spot.isActive() ? 1 : 0);

    return executeQuery(query);
}

bool FeedingRepository::removeSpot(int id)
{
    QSqlQuery query(database());
    query.prepare("DELETE FROM feeding_spots WHERE id = :id");
    query.bindValue(":id", id);
    return executeQuery(query);
}

std::optional<FeedingSpot> FeedingRepository::findSpotById(int id)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_spots WHERE id = :id");
    query.bindValue(":id", id);

    if (executeQuery(query) && query.next()) {
        return mapToSpot(query);
    }
    return std::nullopt;
}

QList<FeedingSpot> FeedingRepository::findAllSpots()
{
    QList<FeedingSpot> spots;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_spots ORDER BY name");

    if (executeQuery(query)) {
        while (query.next()) {
            spots.append(mapToSpot(query));
        }
    }
    return spots;
}

QList<FeedingSpot> FeedingRepository::findSpotsByCaretaker(int caretakerId)
{
    QList<FeedingSpot> spots;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_spots WHERE caretaker_id = :caretaker_id ORDER BY name");
    query.bindValue(":caretaker_id", caretakerId);

    if (executeQuery(query)) {
        while (query.next()) {
            spots.append(mapToSpot(query));
        }
    }
    return spots;
}

QList<FeedingSpot> FeedingRepository::findActiveSpots()
{
    QList<FeedingSpot> spots;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_spots WHERE is_active = 1 ORDER BY name");

    if (executeQuery(query)) {
        while (query.next()) {
            spots.append(mapToSpot(query));
        }
    }
    return spots;
}

QList<FeedingSpot> FeedingRepository::findSpotsNeedingFeeding()
{
    QList<FeedingSpot> spots;
    QSqlQuery query(database());
    query.prepare(R"(
        SELECT * FROM feeding_spots
        WHERE is_active = 1
        AND (last_feeding_time IS NULL OR last_feeding_time < datetime('now', '-24 hours'))
        ORDER BY last_feeding_time ASC
    )");

    if (executeQuery(query)) {
        while (query.next()) {
            spots.append(mapToSpot(query));
        }
    }
    return spots;
}

int FeedingRepository::saveLog(const FeedingLog& log)
{
    QSqlQuery query(database());
    query.prepare(R"(
        INSERT INTO feeding_logs (feeding_spot_id, caretaker_id, animal_id, food_type,
                                  food_amount, water_provided, notes, photo, feeding_time)
        VALUES (:spot_id, :caretaker_id, :animal_id, :food_type,
                :food_amount, :water, :notes, :photo, :feeding_time)
    )");
    query.bindValue(":spot_id", log.getFeedingSpotId());
    query.bindValue(":caretaker_id", log.getCaretakerId());
    query.bindValue(":animal_id", log.getAnimalId() > 0 ? log.getAnimalId() : QVariant());
    query.bindValue(":food_type", log.getFoodType());
    query.bindValue(":food_amount", log.getFoodAmount());
    query.bindValue(":water", log.isWaterProvided() ? 1 : 0);
    query.bindValue(":notes", log.getNotes());
    query.bindValue(":photo", log.getPhoto());
    query.bindValue(":feeding_time", log.getFeedingTime());

    if (executeQuery(query)) {
        // Update last feeding time on the spot
        QSqlQuery updateQuery(database());
        updateQuery.prepare("UPDATE feeding_spots SET last_feeding_time = :time WHERE id = :id");
        updateQuery.bindValue(":time", log.getFeedingTime());
        updateQuery.bindValue(":id", log.getFeedingSpotId());
        executeQuery(updateQuery);

        return query.lastInsertId().toInt();
    }
    return -1;
}

bool FeedingRepository::removeLog(int id)
{
    QSqlQuery query(database());
    query.prepare("DELETE FROM feeding_logs WHERE id = :id");
    query.bindValue(":id", id);
    return executeQuery(query);
}

QList<FeedingLog> FeedingRepository::findLogsBySpot(int spotId)
{
    QList<FeedingLog> logs;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_logs WHERE feeding_spot_id = :spot_id ORDER BY feeding_time DESC");
    query.bindValue(":spot_id", spotId);

    if (executeQuery(query)) {
        while (query.next()) {
            logs.append(mapToLog(query));
        }
    }
    return logs;
}

QList<FeedingLog> FeedingRepository::findLogsByCaretaker(int caretakerId)
{
    QList<FeedingLog> logs;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_logs WHERE caretaker_id = :caretaker_id ORDER BY feeding_time DESC");
    query.bindValue(":caretaker_id", caretakerId);

    if (executeQuery(query)) {
        while (query.next()) {
            logs.append(mapToLog(query));
        }
    }
    return logs;
}

QList<FeedingLog> FeedingRepository::findLogsByAnimal(int animalId)
{
    QList<FeedingLog> logs;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM feeding_logs WHERE animal_id = :animal_id ORDER BY feeding_time DESC");
    query.bindValue(":animal_id", animalId);

    if (executeQuery(query)) {
        while (query.next()) {
            logs.append(mapToLog(query));
        }
    }
    return logs;
}

QList<FeedingLog> FeedingRepository::findRecentLogs(int limit)
{
    QList<FeedingLog> logs;
    QSqlQuery query(database());
    query.prepare(QString("SELECT * FROM feeding_logs ORDER BY feeding_time DESC LIMIT %1").arg(limit));

    if (executeQuery(query)) {
        while (query.next()) {
            logs.append(mapToLog(query));
        }
    }
    return logs;
}

int FeedingRepository::countActiveSpots()
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM feeding_spots WHERE is_active = 1");

    if (executeQuery(query) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int FeedingRepository::countTotalFeedings()
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM feeding_logs");

    if (executeQuery(query) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int FeedingRepository::countFeedingsToday()
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM feeding_logs WHERE DATE(feeding_time) = DATE('now')");

    if (executeQuery(query) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

FeedingSpot FeedingRepository::mapToSpot(const QSqlQuery& query)
{
    FeedingSpot spot;
    spot.setId(query.value("id").toInt());
    spot.setName(query.value("name").toString());
    spot.setLocation(query.value("location").toString());
    spot.setLatitude(query.value("latitude").toDouble());
    spot.setLongitude(query.value("longitude").toDouble());
    spot.setDescription(query.value("description").toString());
    spot.setPhoto(query.value("photo").toString());
    spot.setCapacity(query.value("capacity").toInt());
    spot.setCaretakerId(query.value("caretaker_id").toInt());
    spot.setActive(query.value("is_active").toBool());
    spot.setLastFeedingTime(query.value("last_feeding_time").toDateTime());
    return spot;
}

FeedingLog FeedingRepository::mapToLog(const QSqlQuery& query)
{
    FeedingLog log;
    log.setId(query.value("id").toInt());
    log.setFeedingSpotId(query.value("feeding_spot_id").toInt());
    log.setCaretakerId(query.value("caretaker_id").toInt());
    log.setAnimalId(query.value("animal_id").toInt());
    log.setFoodType(query.value("food_type").toString());
    log.setFoodAmount(query.value("food_amount").toString());
    log.setWaterProvided(query.value("water_provided").toBool());
    log.setNotes(query.value("notes").toString());
    log.setPhoto(query.value("photo").toString());
    log.setFeedingTime(query.value("feeding_time").toDateTime());
    return log;
}
