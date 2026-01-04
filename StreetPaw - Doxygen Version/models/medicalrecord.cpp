/**
 * @file medicalrecord.cpp
 * @brief Implementation of the MedicalRecord class.
 */

#include "medicalrecord.h"

MedicalRecord::MedicalRecord()
    : m_id(-1), m_animalId(-1), m_vetId(-1), m_recordType(RecordType::Checkup) {
  m_recordDate = QDateTime::currentDateTime();
}

MedicalRecord::MedicalRecord(int id, int animalId, int vetId)
    : m_id(id), m_animalId(animalId), m_vetId(vetId),
      m_recordType(RecordType::Checkup) {
  m_recordDate = QDateTime::currentDateTime();
}

QString MedicalRecord::getRecordTypeString() const {
  return recordTypeToString(m_recordType);
}

MedicalRecord::RecordType
MedicalRecord::recordTypeFromString(const QString &str) {
  if (str == "checkup")
    return RecordType::Checkup;
  if (str == "vaccination")
    return RecordType::Vaccination;
  if (str == "treatment")
    return RecordType::Treatment;
  if (str == "neutering")
    return RecordType::Neutering;
  if (str == "surgery")
    return RecordType::Surgery;
  if (str == "other")
    return RecordType::Other;
  return RecordType::Checkup;
}

QString MedicalRecord::recordTypeToString(RecordType type) {
  switch (type) {
  case RecordType::Checkup:
    return "checkup";
  case RecordType::Vaccination:
    return "vaccination";
  case RecordType::Treatment:
    return "treatment";
  case RecordType::Neutering:
    return "neutering";
  case RecordType::Surgery:
    return "surgery";
  case RecordType::Other:
    return "other";
  }
  return "checkup";
}

void MedicalRecord::addTreatment(const QString &info) {
  if (!m_treatment.isEmpty()) {
    m_treatment += "\n";
  }
  m_treatment += info;
}

QString MedicalRecord::getLatestStatus() const {
  return QString("%1 - %2").arg(getRecordTypeString(), m_diagnosis);
}
