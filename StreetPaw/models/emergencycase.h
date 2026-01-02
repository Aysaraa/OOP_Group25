#ifndef EMERGENCYCASE_H
#define EMERGENCYCASE_H

#include <QString>
#include <QDateTime>

class EmergencyCase
{
public:
    enum class Severity { Low, Medium, High, Critical };
    enum class Status { Open, Assigned, InProgress, Resolved, Closed };

    EmergencyCase();
    EmergencyCase(int id, const QString& title, const QString& description);

    int getId() const { return m_id; }
    int getAnimalId() const { return m_animalId; }
    int getReporterId() const { return m_reporterId; }
    int getAssignedVetId() const { return m_assignedVetId; }
    QString getTitle() const { return m_title; }
    QString getDescription() const { return m_description; }
    QString getLocation() const { return m_location; }
    double getLatitude() const { return m_latitude; }
    double getLongitude() const { return m_longitude; }
    QString getPhoto() const { return m_photo; }
    Severity getSeverity() const { return m_severity; }
    Status getStatus() const { return m_status; }
    QString getResolutionNotes() const { return m_resolutionNotes; }
    QDateTime getReportedAt() const { return m_reportedAt; }
    QDateTime getAssignedAt() const { return m_assignedAt; }
    QDateTime getResolvedAt() const { return m_resolvedAt; }

    void setId(int id) { m_id = id; }
    void setAnimalId(int id) { m_animalId = id; }
    void setReporterId(int id) { m_reporterId = id; }
    void setAssignedVetId(int id) { m_assignedVetId = id; }
    void setTitle(const QString& title) { m_title = title; }
    void setDescription(const QString& desc) { m_description = desc; }
    void setLocation(const QString& loc) { m_location = loc; }
    void setLatitude(double lat) { m_latitude = lat; }
    void setLongitude(double lng) { m_longitude = lng; }
    void setPhoto(const QString& photo) { m_photo = photo; }
    void setSeverity(Severity sev) { m_severity = sev; }
    void setStatus(Status status) { m_status = status; }
    void setResolutionNotes(const QString& notes) { m_resolutionNotes = notes; }
    void setReportedAt(const QDateTime& dt) { m_reportedAt = dt; }
    void setAssignedAt(const QDateTime& dt) { m_assignedAt = dt; }
    void setResolvedAt(const QDateTime& dt) { m_resolvedAt = dt; }

    static Severity severityFromString(const QString& str);
    static QString severityToString(Severity sev);
    static Status statusFromString(const QString& str);
    static QString statusToString(Status status);

    void open(const QString& description);
    void assignVet(int vetId);
    void close();

private:
    int m_id;
    int m_animalId;
    int m_reporterId;
    int m_assignedVetId;
    QString m_title;
    QString m_description;
    QString m_location;
    double m_latitude;
    double m_longitude;
    QString m_photo;
    Severity m_severity;
    Status m_status;
    QString m_resolutionNotes;
    QDateTime m_reportedAt;
    QDateTime m_assignedAt;
    QDateTime m_resolvedAt;
    QDateTime m_createdAt;
    QDateTime m_updatedAt;
};

#endif
