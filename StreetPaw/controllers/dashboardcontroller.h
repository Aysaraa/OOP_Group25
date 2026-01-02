#ifndef DASHBOARDCONTROLLER_H
#define DASHBOARDCONTROLLER_H

#include <QObject>
#include "statsservice.h"

class DashboardController : public QObject
{
    Q_OBJECT

public:
    explicit DashboardController(QObject *parent = nullptr);
    ~DashboardController() = default;

    // Statistics
    DashboardStats getStats();

    // Individual stats
    int getTotalAnimals();
    int getCatCount();
    int getDogCount();
    int getAdoptableCount();
    int getActiveFeedingSpots();
    int getFeedingsToday();
    int getOpenEmergencies();
    int getCriticalEmergencies();

signals:
    void statsUpdated(const DashboardStats& stats);

public slots:
    void refreshStats();

private:
    StatsService& m_service;
};

#endif // DASHBOARDCONTROLLER_H
