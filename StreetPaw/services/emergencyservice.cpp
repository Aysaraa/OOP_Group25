#include "emergencyservice.h"
#include "emergencyrepository.h"
#include "notificationservice.h"
#include <QDebug>

EmergencyService& EmergencyService::instance()
{
    static EmergencyService instance;
    return instance;
}

int EmergencyService::createEmergency(const EmergencyCase& emergencyCase)
{
    int id = EmergencyRepository::instance().create(emergencyCase);
    if (id > 0) {
        qInfo() << "[EmergencyService] Emergency case created:" << emergencyCase.getTitle() << "(ID:" << id << ")";

        // Send notification to reporter
        NotificationService::instance().notifyEmergencyReported(
            emergencyCase.getReporterId(),
            id,
            emergencyCase.getLocation()
            );
    }
    return id;
}

bool EmergencyService::updateEmergency(const EmergencyCase& emergencyCase)
{
    bool success = EmergencyRepository::instance().update(emergencyCase);
    if (success) {
        qInfo() << "[EmergencyService] Emergency case updated:" << emergencyCase.getTitle();
    }
    return success;
}

bool EmergencyService::deleteEmergency(int id)
{
    bool success = EmergencyRepository::instance().remove(id);
    if (success) {
        qInfo() << "[EmergencyService] Emergency case deleted, ID:" << id;
    }
    return success;
}

std::optional<EmergencyCase> EmergencyService::getEmergency(int id)
{
    return EmergencyRepository::instance().findById(id);
}

QList<EmergencyCase> EmergencyService::getAllEmergencies()
{
    return EmergencyRepository::instance().findAll();
}

QList<EmergencyCase> EmergencyService::getOpenEmergencies()
{
    return EmergencyRepository::instance().findOpenCases();
}

QList<EmergencyCase> EmergencyService::getEmergenciesByStatus(EmergencyCase::Status status)
{
    return EmergencyRepository::instance().findByStatus(status);
}

QList<EmergencyCase> EmergencyService::getEmergenciesByVet(int vetId)
{
    return EmergencyRepository::instance().findByVet(vetId);
}

QList<EmergencyCase> EmergencyService::getEmergenciesByReporter(int reporterId)
{
    return EmergencyRepository::instance().findByReporter(reporterId);
}

QList<EmergencyCase> EmergencyService::getCriticalEmergencies()
{
    return EmergencyRepository::instance().findBySeverity(EmergencyCase::Severity::Critical);
}

bool EmergencyService::assignVet(int caseId, int vetId)
{
    bool success = EmergencyRepository::instance().assignVet(caseId, vetId);
    if (success) {
        qInfo() << "[EmergencyService] Vet assigned to case:" << caseId << "-> Vet ID:" << vetId;

        // Get case details for notification
        auto ec = EmergencyRepository::instance().findById(caseId);
        if (ec.has_value()) {
            QString animalName = ec->getTitle();
            NotificationService::instance().notifyEmergencyAssigned(vetId, caseId, animalName);
        }
    }
    return success;
}

bool EmergencyService::startProgress(int caseId)
{
    return EmergencyRepository::instance().updateStatus(caseId, EmergencyCase::Status::InProgress);
}

bool EmergencyService::resolveCase(int caseId, const QString& notes)
{
    auto ec = EmergencyRepository::instance().findById(caseId);
    if (ec.has_value()) {
        EmergencyCase updated = ec.value();
        updated.setResolutionNotes(notes);
        updated.setStatus(EmergencyCase::Status::Resolved);
        updated.setResolvedAt(QDateTime::currentDateTime());

        bool success = EmergencyRepository::instance().update(updated);
        if (success) {
            // Notify reporter that case is resolved
            NotificationService::instance().notifyEmergencyResolved(
                updated.getReporterId(),
                caseId
                );
        }
        return success;
    }
    return false;
}

bool EmergencyService::closeCase(int caseId, const QString& notes)
{
    auto ec = EmergencyRepository::instance().findById(caseId);
    if (ec.has_value()) {
        EmergencyCase updated = ec.value();
        updated.setResolutionNotes(notes);
        updated.setStatus(EmergencyCase::Status::Closed);
        updated.setResolvedAt(QDateTime::currentDateTime());

        bool success = EmergencyRepository::instance().update(updated);
        if (success) {
            // Notify reporter that case is closed
            NotificationService::instance().notifyEmergencyResolved(
                updated.getReporterId(),
                caseId
                );
        }
        return success;
    }
    return false;
}

int EmergencyService::quickReport(const QString& title, const QString& description,
                                  const QString& location, int reporterId,
                                  EmergencyCase::Severity severity)
{
    EmergencyCase ec;
    ec.setTitle(title);
    ec.setDescription(description);
    ec.setLocation(location);
    ec.setReporterId(reporterId);
    ec.setSeverity(severity);
    ec.setStatus(EmergencyCase::Status::Open);
    ec.setReportedAt(QDateTime::currentDateTime());
    return createEmergency(ec);
}

int EmergencyService::getOpenCount()
{
    return EmergencyRepository::instance().countOpenCases();
}

int EmergencyService::getCriticalCount()
{
    return EmergencyRepository::instance().findBySeverity(EmergencyCase::Severity::Critical).count();
}

int EmergencyService::getTotalCount()
{
    return EmergencyRepository::instance().countAll();
}

int EmergencyService::getResolvedTodayCount()
{
    return EmergencyRepository::instance().countByStatus(EmergencyCase::Status::Resolved);
}
