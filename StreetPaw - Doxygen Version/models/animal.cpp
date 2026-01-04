/**
 * @file animal.cpp
 * @brief Implementation of the Animal class.
 */

#include "animal.h"

Animal::Animal()
    : m_id(-1), m_speciesId(1), m_latitude(0.0), m_longitude(0.0),
      m_status(Status::NeedsMedicalCheck), m_isNeutered(false),
      m_isVaccinated(false), m_isAdoptable(false), m_reportedBy(-1) {}

Animal::Animal(int id, const QString &name, int speciesId)
    : m_id(id), m_name(name), m_speciesId(speciesId), m_latitude(0.0),
      m_longitude(0.0), m_status(Status::NeedsMedicalCheck),
      m_isNeutered(false), m_isVaccinated(false), m_isAdoptable(false),
      m_reportedBy(-1) {}

QString Animal::getStatusString() const { return statusToString(m_status); }

Animal::Status Animal::statusFromString(const QString &statusStr) {
  if (statusStr == "needs_medical_check")
    return Status::NeedsMedicalCheck;
  if (statusStr == "under_treatment")
    return Status::UnderTreatment;
  if (statusStr == "healthy")
    return Status::Healthy;
  if (statusStr == "neutered")
    return Status::Neutered;
  if (statusStr == "adopted")
    return Status::Adopted;
  if (statusStr == "deceased")
    return Status::Deceased;
  return Status::NeedsMedicalCheck;
}

QString Animal::statusToString(Status status) {
  switch (status) {
  case Status::NeedsMedicalCheck:
    return "needs_medical_check";
  case Status::UnderTreatment:
    return "under_treatment";
  case Status::Healthy:
    return "healthy";
  case Status::Neutered:
    return "neutered";
  case Status::Adopted:
    return "adopted";
  case Status::Deceased:
    return "deceased";
  }
  return "needs_medical_check";
}

QString Animal::getSummary() const {
  return QString("%1 - %2 (%3)").arg(m_name, m_breed, getStatusString());
}
