#ifndef FEEDINGREPOSITORY_H
#define FEEDINGREPOSITORY_H

#include "baserepository.h"
#include "feedingspot.h"
#include "feedinglog.h"
#include <QList>
#include <optional>

class FeedingRepository : public BaseRepository
{
public:
    FeedingRepository() = default;

    // FeedingSpot CRUD
    int saveSpot(const FeedingSpot& spot);
    bool updateSpot(const FeedingSpot& spot);
    bool removeSpot(int id);

    // FeedingSpot Queries
    std::optional<FeedingSpot> findSpotById(int id);
    QList<FeedingSpot> findAllSpots();
    QList<FeedingSpot> findSpotsByCaretaker(int caretakerId);
    QList<FeedingSpot> findActiveSpots();
    QList<FeedingSpot> findSpotsNeedingFeeding();

    // FeedingLog CRUD
    int saveLog(const FeedingLog& log);
    bool removeLog(int id);

    // FeedingLog Queries
    QList<FeedingLog> findLogsBySpot(int spotId);
    QList<FeedingLog> findLogsByCaretaker(int caretakerId);
    QList<FeedingLog> findLogsByAnimal(int animalId);
    QList<FeedingLog> findRecentLogs(int limit = 50);

    // Statistics
    int countActiveSpots();
    int countTotalFeedings();
    int countFeedingsToday();

private:
    FeedingSpot mapToSpot(const QSqlQuery& query);
    FeedingLog mapToLog(const QSqlQuery& query);
};

#endif // FEEDINGREPOSITORY_H
