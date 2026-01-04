/**
 * @file adoptioncontroller.cpp
 * @brief Implementation of the AdoptionController class.
 */

#include "adoptioncontroller.h"
#include "animalservice.h"
#include <QDebug>

// For now, simplified implementation
// In full version, this would use AdoptionService

AdoptionController::AdoptionController(QObject *parent) : QObject(parent) {}

int AdoptionController::createApplication(
    const AdoptionApplication &application) {
  // Simplified - would use AdoptionService/Repository
  qInfo() << "[AdoptionController] Application created";
  emit applicationCreated(0);
  emit dataChanged();
  return 0;
}

bool AdoptionController::updateApplication(
    const AdoptionApplication &application) {
  qInfo() << "[AdoptionController] Application updated";
  emit applicationUpdated(application.getId());
  emit dataChanged();
  return true;
}

bool AdoptionController::removeApplication(int id) {
  qInfo() << "[AdoptionController] Application removed, ID:" << id;
  emit dataChanged();
  return true;
}

QList<AdoptionApplication> AdoptionController::getAllApplications() {
  return QList<AdoptionApplication>();
}

QList<AdoptionApplication> AdoptionController::getPendingApplications() {
  return QList<AdoptionApplication>();
}

QList<AdoptionApplication>
AdoptionController::getApplicationsByAnimal(int animalId) {
  Q_UNUSED(animalId);
  return QList<AdoptionApplication>();
}

QList<AdoptionApplication>
AdoptionController::getApplicationsByApplicant(int applicantId) {
  Q_UNUSED(applicantId);
  return QList<AdoptionApplication>();
}

std::optional<AdoptionApplication>
AdoptionController::getApplicationById(int id) {
  Q_UNUSED(id);
  return std::nullopt;
}

bool AdoptionController::approveApplication(int appId, int reviewerId,
                                            const QString &notes) {
  Q_UNUSED(notes);
  qInfo() << "[AdoptionController] Application approved, ID:" << appId
          << "by:" << reviewerId;
  emit applicationApproved(appId);
  emit dataChanged();
  return true;
}

bool AdoptionController::rejectApplication(int appId, int reviewerId,
                                           const QString &notes) {
  Q_UNUSED(notes);
  qInfo() << "[AdoptionController] Application rejected, ID:" << appId
          << "by:" << reviewerId;
  emit applicationRejected(appId);
  emit dataChanged();
  return true;
}

bool AdoptionController::withdrawApplication(int appId) {
  qInfo() << "[AdoptionController] Application withdrawn, ID:" << appId;
  emit dataChanged();
  return true;
}
