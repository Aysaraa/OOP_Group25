#include "adoptionrepository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

AdoptionRepository& AdoptionRepository::instance()
{
    static AdoptionRepository instance;
    return instance;
}

int AdoptionRepository::create(const AdoptionApplication& application)
{
    QSqlQuery query(database());
    query.prepare(R"(
        INSERT INTO adoption_applications
        (animal_id, applicant_id, status, applicant_info, home_environment,
         experience_with_pets, reason_for_adoption, applied_at)
        VALUES (?, ?, ?, ?, ?, ?, ?, CURRENT_TIMESTAMP)
    )");

    query.addBindValue(application.getAnimalId());
    query.addBindValue(application.getApplicantId());
    query.addBindValue(AdoptionApplication::statusToString(application.getStatus()));

    // Combine applicant details into applicant_info JSON-like string
    QString applicantInfo = QString("Name: %1\nPhone: %2\nAddress: %3")
                                .arg(application.getApplicantName())
                                .arg(application.getApplicantPhone())
                                .arg(application.getApplicantAddress());
    query.addBindValue(applicantInfo);

    query.addBindValue(application.getHomeType());
    query.addBindValue(application.getExperience());
    query.addBindValue(application.getApplicationText());

    if (!query.exec()) {
        qWarning() << "[AdoptionRepository] Create failed:" << query.lastError().text();
        return -1;
    }

    int newId = query.lastInsertId().toInt();
    qDebug() << "[AdoptionRepository] Created application ID:" << newId;
    return newId;
}

bool AdoptionRepository::update(const AdoptionApplication& application)
{
    QSqlQuery query(database());
    query.prepare(R"(
        UPDATE adoption_applications SET
            status = ?,
            reviewed_by = ?,
            reviewed_at = ?,
            admin_notes = ?,
            updated_at = CURRENT_TIMESTAMP
        WHERE id = ?
    )");

    query.addBindValue(AdoptionApplication::statusToString(application.getStatus()));
    query.addBindValue(application.getReviewedBy() > 0 ? application.getReviewedBy() : QVariant());
    query.addBindValue(application.getReviewedAt().isValid() ? application.getReviewedAt() : QVariant());

    QString adminNotes = application.getAdminNotes();
    if (!application.getRejectionReason().isEmpty()) {
        adminNotes = "Rejection Reason: " + application.getRejectionReason();
    }
    query.addBindValue(adminNotes);
    query.addBindValue(application.getId());

    if (!query.exec()) {
        qWarning() << "[AdoptionRepository] Update failed:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool AdoptionRepository::remove(int id)
{
    QSqlQuery query(database());
    query.prepare("DELETE FROM adoption_applications WHERE id = ?");
    query.addBindValue(id);

    if (!query.exec()) {
        qWarning() << "[AdoptionRepository] Remove failed:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

std::optional<AdoptionApplication> AdoptionRepository::findById(int id)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM adoption_applications WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        return mapToApplication(query);
    }

    return std::nullopt;
}

QList<AdoptionApplication> AdoptionRepository::findAll()
{
    QList<AdoptionApplication> applications;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM adoption_applications ORDER BY applied_at DESC");

    if (query.exec()) {
        while (query.next()) {
            applications.append(mapToApplication(query));
        }
    }

    return applications;
}

QList<AdoptionApplication> AdoptionRepository::findByAnimalId(int animalId)
{
    QList<AdoptionApplication> applications;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM adoption_applications WHERE animal_id = ? ORDER BY applied_at DESC");
    query.addBindValue(animalId);

    if (query.exec()) {
        while (query.next()) {
            applications.append(mapToApplication(query));
        }
    }

    return applications;
}

QList<AdoptionApplication> AdoptionRepository::findByApplicantId(int applicantId)
{
    QList<AdoptionApplication> applications;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM adoption_applications WHERE applicant_id = ? ORDER BY applied_at DESC");
    query.addBindValue(applicantId);

    if (query.exec()) {
        while (query.next()) {
            applications.append(mapToApplication(query));
        }
    }

    return applications;
}

QList<AdoptionApplication> AdoptionRepository::findByStatus(AdoptionApplication::Status status)
{
    QList<AdoptionApplication> applications;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM adoption_applications WHERE status = ? ORDER BY applied_at DESC");
    query.addBindValue(AdoptionApplication::statusToString(status));

    if (query.exec()) {
        while (query.next()) {
            applications.append(mapToApplication(query));
        }
    }

    return applications;
}

QList<AdoptionApplication> AdoptionRepository::findPending()
{
    return findByStatus(AdoptionApplication::Status::Pending);
}

int AdoptionRepository::countByStatus(AdoptionApplication::Status status)
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM adoption_applications WHERE status = ?");
    query.addBindValue(AdoptionApplication::statusToString(status));

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return 0;
}

bool AdoptionRepository::hasActiveApplication(int animalId, int applicantId)
{
    QSqlQuery query(database());
    query.prepare(R"(
        SELECT COUNT(*) FROM adoption_applications
        WHERE animal_id = ? AND applicant_id = ?
        AND status IN ('pending', 'under_review')
    )");
    query.addBindValue(animalId);
    query.addBindValue(applicantId);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }

    return false;
}

AdoptionApplication AdoptionRepository::mapToApplication(const QSqlQuery& query)
{
    AdoptionApplication app;
    app.setId(query.value("id").toInt());
    app.setAnimalId(query.value("animal_id").toInt());
    app.setApplicantId(query.value("applicant_id").toInt());
    app.setStatus(AdoptionApplication::statusFromString(query.value("status").toString()));
    app.setApplicantInfo(query.value("applicant_info").toString());
    app.setHomeEnvironment(query.value("home_environment").toString());
    app.setExperienceWithPets(query.value("experience_with_pets").toString());
    app.setReasonForAdoption(query.value("reason_for_adoption").toString());
    app.setAdminNotes(query.value("admin_notes").toString());
    app.setReviewedBy(query.value("reviewed_by").toInt());
    app.setAppliedAt(query.value("applied_at").toDateTime());
    app.setReviewedAt(query.value("reviewed_at").toDateTime());

    // Parse applicant info to extract name, phone, address
    QString info = query.value("applicant_info").toString();
    QStringList lines = info.split("\n");
    for (const QString& line : lines) {
        if (line.startsWith("Name: ")) {
            app.setApplicantName(line.mid(6));
        } else if (line.startsWith("Phone: ")) {
            app.setApplicantPhone(line.mid(7));
        } else if (line.startsWith("Address: ")) {
            app.setApplicantAddress(line.mid(9));
        }
    }

    app.setHomeType(query.value("home_environment").toString());
    app.setExperience(query.value("experience_with_pets").toString());
    app.setApplicationText(query.value("reason_for_adoption").toString());

    // Parse rejection reason from admin notes
    QString adminNotes = query.value("admin_notes").toString();
    if (adminNotes.startsWith("Rejection Reason: ")) {
        app.setRejectionReason(adminNotes.mid(18));
    }

    return app;
}
