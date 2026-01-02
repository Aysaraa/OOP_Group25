#ifndef EMERGENCYCONTROLLER_H
#define EMERGENCYCONTROLLER_H

#include <QObject>
#include <QList>
#include "emergencycase.h"
#include "emergencyservice.h"

class EmergencyController : public QObject
{
    Q_OBJECT

public:
    explicit EmergencyController(QObject *parent = nullptr);
    ~EmergencyController() = default;

    // CRUD Operations
    int createEmergency(const EmergencyCase& emergency);
    bool updateEmergency(const EmergencyCase& emergency);
    bool removeEmergency(int id);

    // Query Operations
    QList<EmergencyCase> getAllEmergencies();
    QList<EmergencyCase> getOpenEmergencies();
    QList<EmergencyCase> getCriticalEmergencies();
    QList<EmergencyCase> getEmergenciesByVet(int vetId);
    std::optional<EmergencyCase> getEmergencyById(int id);

    // Workflow Operations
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

signals:
    void emergencyCreated(int caseId);
    void emergencyUpdated(int caseId);
    void emergencyRemoved(int caseId);
    void vetAssigned(int caseId, int vetId);
    void caseClosed(int caseId);
    void dataChanged();

private:
    EmergencyService& m_service;
};

#endif // EMERGENCYCONTROLLER_H
