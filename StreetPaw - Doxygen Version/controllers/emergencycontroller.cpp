/**
 * @file emergencycontroller.cpp
 * @brief Implementation of the EmergencyController class.
 */

#include "emergencycontroller.h"
#include <QDebug>

EmergencyController::EmergencyController(QObject *parent)
    : QObject(parent), m_service(EmergencyService::instance()) {}

int EmergencyController::createEmergency(const EmergencyCase &emergency) {
  int id = m_service.createEmergency(emergency);
  if (id > 0) {
    emit emergencyCreated(id);
    emit dataChanged();
    qInfo() << "[EmergencyController] Emergency created, ID:" << id;
  }
  return id;
}

bool EmergencyController::updateEmergency(const EmergencyCase &emergency) {
  bool success = m_service.updateEmergency(emergency);
  if (success) {
    emit emergencyUpdated(emergency.getId());
    emit dataChanged();
    qInfo() << "[EmergencyController] Emergency updated, ID:"
            << emergency.getId();
  }
  return success;
}

bool EmergencyController::removeEmergency(int id) {
  bool success = m_service.deleteEmergency(id);
  if (success) {
    emit emergencyRemoved(id);
    emit dataChanged();
    qInfo() << "[EmergencyController] Emergency removed, ID:" << id;
  }
  return success;
}

QList<EmergencyCase> EmergencyController::getAllEmergencies() {
  return m_service.getAllEmergencies();
}

QList<EmergencyCase> EmergencyController::getOpenEmergencies() {
  return m_service.getOpenEmergencies();
}

QList<EmergencyCase> EmergencyController::getCriticalEmergencies() {
  return m_service.getCriticalEmergencies();
}

QList<EmergencyCase> EmergencyController::getEmergenciesByVet(int vetId) {
  return m_service.getEmergenciesByVet(vetId);
}

std::optional<EmergencyCase> EmergencyController::getEmergencyById(int id) {
  return m_service.getEmergency(id);
}

bool EmergencyController::assignVet(int caseId, int vetId) {
  bool success = m_service.assignVet(caseId, vetId);
  if (success) {
    emit vetAssigned(caseId, vetId);
    emit dataChanged();
    qInfo() << "[EmergencyController] Vet assigned to case:" << caseId;
  }
  return success;
}

bool EmergencyController::startProgress(int caseId) {
  bool success = m_service.startProgress(caseId);
  if (success)
    emit dataChanged();
  return success;
}

bool EmergencyController::resolveCase(int caseId, const QString &notes) {
  bool success = m_service.resolveCase(caseId, notes);
  if (success)
    emit dataChanged();
  return success;
}

bool EmergencyController::closeCase(int caseId, const QString &notes) {
  bool success = m_service.closeCase(caseId, notes);
  if (success) {
    emit caseClosed(caseId);
    emit dataChanged();
    qInfo() << "[EmergencyController] Case closed, ID:" << caseId;
  }
  return success;
}

int EmergencyController::quickReport(const QString &title,
                                     const QString &description,
                                     const QString &location, int reporterId,
                                     EmergencyCase::Severity severity) {
  int id =
      m_service.quickReport(title, description, location, reporterId, severity);
  if (id > 0) {
    emit emergencyCreated(id);
    emit dataChanged();
  }
  return id;
}

int EmergencyController::getOpenCount() { return m_service.getOpenCount(); }

int EmergencyController::getCriticalCount() {
  return m_service.getCriticalCount();
}
