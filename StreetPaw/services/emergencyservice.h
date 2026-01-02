#ifndef EMERGENCYSERVICE_H
#define EMERGENCYSERVICE_H

#include <QString>
#include <QList>
#include <optional>
#include "emergencycase.h"

class EmergencyService
{
public:
    static EmergencyService& instance();

    // CRUD
    int createEmergency(const EmergencyCase& emergencyCase);
    bool updateEmergency(const EmergencyCase& emergencyCase);
    bool deleteEmergency(int id);

    // Queries
    std::optional<EmergencyCase> getEmergency(int id);
    QList<EmergencyCase> getAllEmergencies();
    QList<EmergencyCase> getOpenEmergencies();
    QList<EmergencyCase> getEmergenciesByStatus(EmergencyCase::Status status);
    QList<EmergencyCase> getEmergenciesByVet(int vetId);
    QList<EmergencyCase> getEmergenciesByReporter(int reporterId);
    QList<EmergencyCase> getCriticalEmergencies();

    // Actions
    bool assignVet(int caseId, int vetId);
    bool startProgress(int caseId);
    bool resolveCase(int caseId, const QString& notes);
    bool closeCase(int caseId, const QString& notes);

    // Quick Report
    int quickReport(const QString& title, const QString& description,
                    const QString& location, int reporterId,
                    EmergencyCase::Severity severity = EmergencyCase::Severity::Medium);

    // Statistics
    int getOpenCount();
    int getCriticalCount();
    int getTotalCount();
    int getResolvedTodayCount();

private:
    EmergencyService() = default;
    ~EmergencyService() = default;
    EmergencyService(const EmergencyService&) = delete;
    EmergencyService& operator=(const EmergencyService&) = delete;
};

#endif // EMERGENCYSERVICE_H
