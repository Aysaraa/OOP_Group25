#ifndef FEEDINGCONTROLLER_H
#define FEEDINGCONTROLLER_H

#include <QObject>
#include <QList>
#include "feedingspot.h"
#include "feedinglog.h"
#include "feedingservice.h"

class FeedingController : public QObject
{
    Q_OBJECT

public:
    explicit FeedingController(QObject *parent = nullptr);
    ~FeedingController() = default;

    // Feeding Spot Operations
    int addFeedingSpot(const FeedingSpot& spot);
    bool updateFeedingSpot(const FeedingSpot& spot);
    bool removeFeedingSpot(int id);

    // Query Operations
    QList<FeedingSpot> getAllFeedingSpots();
    QList<FeedingSpot> getActiveFeedingSpots();
    QList<FeedingSpot> getSpotsNeedingFeeding();
    QList<FeedingSpot> getSpotsByCaretaker(int caretakerId);
    std::optional<FeedingSpot> getFeedingSpotById(int id);

    // Feeding Log Operations
    int logFeeding(const FeedingLog& log);
    int quickFeed(int spotId, int caretakerId, const QString& notes = "");
    QList<FeedingLog> getLogsBySpot(int spotId);
    QList<FeedingLog> getRecentLogs(int limit = 50);

    // Statistics
    int getActiveSpotCount();
    int getTodayFeedingsCount();

signals:
    void feedingSpotAdded(int spotId);
    void feedingSpotUpdated(int spotId);
    void feedingSpotRemoved(int spotId);
    void feedingLogged(int logId);
    void dataChanged();

private:
    FeedingService& m_service;
};

#endif // FEEDINGCONTROLLER_H
