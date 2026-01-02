#ifndef EMERGENCYREPOSITORY_H
#define EMERGENCYREPOSITORY_H

#include "baserepository.h"
#include "emergencycase.h"
#include <QList>
#include <optional>

class EmergencyRepository : public BaseRepository
{
public:
    static EmergencyRepository& instance();

    // CRUD
    int create(const EmergencyCase& emergencyCase);
    bool update(const EmergencyCase& emergencyCase);
    bool remove(int id);
    std::optional<EmergencyCase> findById(int id);
    QList<EmergencyCase> findAll();

    // Queries
    QList<EmergencyCase> findOpenCases();
    QList<EmergencyCase> findByStatus(EmergencyCase::Status status);
    QList<EmergencyCase> findBySeverity(EmergencyCase::Severity severity);
    QList<EmergencyCase> findByVet(int vetId);
    QList<EmergencyCase> findByReporter(int reporterId);

    // Actions
    bool assignVet(int caseId, int vetId);
    bool updateStatus(int caseId, EmergencyCase::Status status);

    // Stats
    int countAll();
    int countOpenCases();
    int countByStatus(EmergencyCase::Status status);

private:
    EmergencyRepository() = default;
    EmergencyCase mapToEmergencyCase(const QSqlQuery& query);
};

#endif // EMERGENCYREPOSITORY_H
