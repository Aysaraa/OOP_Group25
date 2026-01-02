#ifndef MEDICALRECORD_H
#define MEDICALRECORD_H

#include <QString>
#include <QDateTime>

class MedicalRecord
{
public:
    enum class RecordType {
        Checkup,
        Vaccination,
        Treatment,
        Neutering,
        Surgery,
        Other
    };

    MedicalRecord();
    MedicalRecord(int id, int animalId, int vetId);

    // Getters
    int getId() const { return m_id; }
    int getAnimalId() const { return m_animalId; }
    int getVetId() const { return m_vetId; }
    RecordType getRecordType() const { return m_recordType; }
    QString getRecordTypeString() const;
    QString getDiagnosis() const { return m_diagnosis; }
    QString getTreatment() const { return m_treatment; }
    QString getVaccinationInfo() const { return m_vaccinationInfo; }
    QString getNotes() const { return m_notes; }
    QDateTime getRecordDate() const { return m_recordDate; }
    QDateTime getNextCheckupDate() const { return m_nextCheckupDate; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    // Setters
    void setId(int id) { m_id = id; }
    void setAnimalId(int id) { m_animalId = id; }
    void setVetId(int id) { m_vetId = id; }
    void setRecordType(RecordType type) { m_recordType = type; }
    void setDiagnosis(const QString& diagnosis) { m_diagnosis = diagnosis; }
    void setTreatment(const QString& treatment) { m_treatment = treatment; }
    void setVaccinationInfo(const QString& info) { m_vaccinationInfo = info; }
    void setNotes(const QString& notes) { m_notes = notes; }
    void setRecordDate(const QDateTime& date) { m_recordDate = date; }
    void setNextCheckupDate(const QDateTime& date) { m_nextCheckupDate = date; }

    // Utility
    static RecordType recordTypeFromString(const QString& str);
    static QString recordTypeToString(RecordType type);
    void addTreatment(const QString& info);
    QString getLatestStatus() const;

private:
    int m_id;
    int m_animalId;
    int m_vetId;
    RecordType m_recordType;
    QString m_diagnosis;
    QString m_treatment;
    QString m_vaccinationInfo;
    QString m_notes;
    QDateTime m_recordDate;
    QDateTime m_nextCheckupDate;
    QDateTime m_createdAt;
};

#endif // MEDICALRECORD_H
