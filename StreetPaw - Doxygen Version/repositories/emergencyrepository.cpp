/**
 * @file emergencyrepository.cpp
 * @brief Implementation of the EmergencyRepository class.
 */

#include "emergencyrepository.h"
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

EmergencyRepository &EmergencyRepository::instance() {
  static EmergencyRepository instance;
  return instance;
}

int EmergencyRepository::create(const EmergencyCase &ec) {
  QSqlQuery query(database());
  query.prepare(R"(
        INSERT INTO emergency_cases
        (animal_id, reporter_id, assigned_vet_id, title, description, location,
         latitude, longitude, photo, severity, status, reported_at)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, CURRENT_TIMESTAMP)
    )");

  query.addBindValue(ec.getAnimalId() > 0 ? ec.getAnimalId() : QVariant());
  query.addBindValue(ec.getReporterId());
  query.addBindValue(ec.getAssignedVetId() > 0 ? ec.getAssignedVetId()
                                               : QVariant());
  query.addBindValue(ec.getTitle());
  query.addBindValue(ec.getDescription());
  query.addBindValue(ec.getLocation());
  query.addBindValue(ec.getLatitude());
  query.addBindValue(ec.getLongitude());
  query.addBindValue(ec.getPhoto());
  query.addBindValue(EmergencyCase::severityToString(ec.getSeverity()));
  query.addBindValue(EmergencyCase::statusToString(ec.getStatus()));

  if (!query.exec()) {
    qWarning() << "[EmergencyRepository] Create failed:"
               << query.lastError().text();
    return -1;
  }

  int newId = query.lastInsertId().toInt();
  qDebug() << "[EmergencyRepository] Created emergency ID:" << newId;
  return newId;
}

bool EmergencyRepository::update(const EmergencyCase &ec) {
  QSqlQuery query(database());
  query.prepare(R"(
        UPDATE emergency_cases SET
            animal_id = ?,
            assigned_vet_id = ?,
            title = ?,
            description = ?,
            location = ?,
            latitude = ?,
            longitude = ?,
            photo = ?,
            severity = ?,
            status = ?,
            resolution_notes = ?,
            assigned_at = ?,
            resolved_at = ?,
            updated_at = CURRENT_TIMESTAMP
        WHERE id = ?
    )");

  query.addBindValue(ec.getAnimalId() > 0 ? ec.getAnimalId() : QVariant());
  query.addBindValue(ec.getAssignedVetId() > 0 ? ec.getAssignedVetId()
                                               : QVariant());
  query.addBindValue(ec.getTitle());
  query.addBindValue(ec.getDescription());
  query.addBindValue(ec.getLocation());
  query.addBindValue(ec.getLatitude());
  query.addBindValue(ec.getLongitude());
  query.addBindValue(ec.getPhoto());
  query.addBindValue(EmergencyCase::severityToString(ec.getSeverity()));
  query.addBindValue(EmergencyCase::statusToString(ec.getStatus()));
  query.addBindValue(ec.getResolutionNotes());
  query.addBindValue(ec.getAssignedAt().isValid() ? ec.getAssignedAt()
                                                  : QVariant());
  query.addBindValue(ec.getResolvedAt().isValid() ? ec.getResolvedAt()
                                                  : QVariant());
  query.addBindValue(ec.getId());

  if (!query.exec()) {
    qWarning() << "[EmergencyRepository] Update failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

bool EmergencyRepository::remove(int id) {
  QSqlQuery query(database());
  query.prepare("DELETE FROM emergency_cases WHERE id = ?");
  query.addBindValue(id);

  if (!query.exec()) {
    qWarning() << "[EmergencyRepository] Remove failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

std::optional<EmergencyCase> EmergencyRepository::findById(int id) {
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases WHERE id = ?");
  query.addBindValue(id);

  if (query.exec() && query.next()) {
    return mapToEmergencyCase(query);
  }

  return std::nullopt;
}

QList<EmergencyCase> EmergencyRepository::findAll() {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases ORDER BY reported_at DESC");

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

QList<EmergencyCase> EmergencyRepository::findOpenCases() {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare(
      "SELECT * FROM emergency_cases WHERE status IN ('open', 'assigned', "
      "'in_progress') ORDER BY severity DESC, reported_at DESC");

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

QList<EmergencyCase>
EmergencyRepository::findByStatus(EmergencyCase::Status status) {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases WHERE status = ? ORDER BY "
                "reported_at DESC");
  query.addBindValue(EmergencyCase::statusToString(status));

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

QList<EmergencyCase>
EmergencyRepository::findBySeverity(EmergencyCase::Severity severity) {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases WHERE severity = ? ORDER BY "
                "reported_at DESC");
  query.addBindValue(EmergencyCase::severityToString(severity));

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

QList<EmergencyCase> EmergencyRepository::findByVet(int vetId) {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases WHERE assigned_vet_id = ? ORDER "
                "BY reported_at DESC");
  query.addBindValue(vetId);

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

QList<EmergencyCase> EmergencyRepository::findByReporter(int reporterId) {
  QList<EmergencyCase> cases;
  QSqlQuery query(database());
  query.prepare("SELECT * FROM emergency_cases WHERE reporter_id = ? ORDER BY "
                "reported_at DESC");
  query.addBindValue(reporterId);

  if (query.exec()) {
    while (query.next()) {
      cases.append(mapToEmergencyCase(query));
    }
  }

  return cases;
}

bool EmergencyRepository::assignVet(int caseId, int vetId) {
  QSqlQuery query(database());
  query.prepare(R"(
        UPDATE emergency_cases SET
            assigned_vet_id = ?,
            status = 'assigned',
            assigned_at = CURRENT_TIMESTAMP,
            updated_at = CURRENT_TIMESTAMP
        WHERE id = ?
    )");
  query.addBindValue(vetId);
  query.addBindValue(caseId);

  if (!query.exec()) {
    qWarning() << "[EmergencyRepository] Assign vet failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

bool EmergencyRepository::updateStatus(int caseId,
                                       EmergencyCase::Status status) {
  QSqlQuery query(database());
  query.prepare("UPDATE emergency_cases SET status = ?, updated_at = "
                "CURRENT_TIMESTAMP WHERE id = ?");
  query.addBindValue(EmergencyCase::statusToString(status));
  query.addBindValue(caseId);

  if (!query.exec()) {
    qWarning() << "[EmergencyRepository] Update status failed:"
               << query.lastError().text();
    return false;
  }

  return query.numRowsAffected() > 0;
}

int EmergencyRepository::countAll() {
  QSqlQuery query(database());
  query.prepare("SELECT COUNT(*) FROM emergency_cases");

  if (query.exec() && query.next()) {
    return query.value(0).toInt();
  }

  return 0;
}

int EmergencyRepository::countOpenCases() {
  QSqlQuery query(database());
  query.prepare("SELECT COUNT(*) FROM emergency_cases WHERE status IN ('open', "
                "'assigned', 'in_progress')");

  if (query.exec() && query.next()) {
    return query.value(0).toInt();
  }

  return 0;
}

int EmergencyRepository::countByStatus(EmergencyCase::Status status) {
  QSqlQuery query(database());
  query.prepare("SELECT COUNT(*) FROM emergency_cases WHERE status = ?");
  query.addBindValue(EmergencyCase::statusToString(status));

  if (query.exec() && query.next()) {
    return query.value(0).toInt();
  }

  return 0;
}

EmergencyCase EmergencyRepository::mapToEmergencyCase(const QSqlQuery &query) {
  EmergencyCase ec;
  ec.setId(query.value("id").toInt());
  ec.setAnimalId(query.value("animal_id").toInt());
  ec.setReporterId(query.value("reporter_id").toInt());
  ec.setAssignedVetId(query.value("assigned_vet_id").toInt());
  ec.setTitle(query.value("title").toString());
  ec.setDescription(query.value("description").toString());
  ec.setLocation(query.value("location").toString());
  ec.setLatitude(query.value("latitude").toDouble());
  ec.setLongitude(query.value("longitude").toDouble());
  ec.setPhoto(query.value("photo").toString());
  ec.setSeverity(
      EmergencyCase::severityFromString(query.value("severity").toString()));
  ec.setStatus(
      EmergencyCase::statusFromString(query.value("status").toString()));
  ec.setResolutionNotes(query.value("resolution_notes").toString());
  ec.setReportedAt(query.value("reported_at").toDateTime());
  ec.setAssignedAt(query.value("assigned_at").toDateTime());
  ec.setResolvedAt(query.value("resolved_at").toDateTime());
  return ec;
}
