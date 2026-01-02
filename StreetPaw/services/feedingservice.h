#ifndef FEEDINGSERVICE_H
#define FEEDINGSERVICE_H

#include <QString>
#include <QList>
#include <optional>
#include "feedingspot.h"
#include "feedinglog.h"
#include "feedingrepository.h"

class FeedingService
{
public:
    static FeedingService& instance();

    // Feeding Spots
    int addFeedingSpot(const FeedingSpot& spot);
    bool updateFeedingSpot(const FeedingSpot& spot);
    bool deleteFeedingSpot(int id);
    std::optional<FeedingSpot> getFeedingSpot(int id);
    QList<FeedingSpot> getAllFeedingSpots();
    QList<FeedingSpot> getActiveFeedingSpots();
    QList<FeedingSpot> getSpotsNeedingFeeding();
    QList<FeedingSpot> getSpotsByCaretaker(int caretakerId);

    // Feeding Logs
    int logFeeding(const FeedingLog& log);
    QList<FeedingLog> getLogsBySpot(int spotId);
    QList<FeedingLog> getLogsByCaretaker(int caretakerId);
    QList<FeedingLog> getRecentLogs(int limit = 50);

    // Quick Actions
    int quickFeed(int spotId, int caretakerId, const QString& notes = "");

    // Statistics
    int getActiveSpotCount();
    int getTotalFeedingsCount();
    int getTodayFeedingsCount();
    int getSpotsNeedingFeedingCount();

private:
    FeedingService() = default;
    ~FeedingService() = default;
    FeedingService(const FeedingService&) = delete;
    FeedingService& operator=(const FeedingService&) = delete;

    FeedingRepository m_repository;
};

#endif // FEEDINGSERVICE_H
