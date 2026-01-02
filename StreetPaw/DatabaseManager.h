#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    static DatabaseManager& instance();

    bool initialize();
    bool isConnected() const;
    QSqlDatabase& database();

    bool executeQuery(const QString& query);
    QSqlQuery executeSelectQuery(const QString& query);

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool createTables();
    bool createUsersTable();
    bool createAnimalsTable();
    bool createMedicalRecordsTable();
    bool createFeedingSpotsTable();
    bool createFeedingLogsTable();
    bool createEmergencyCasesTable();
    bool createAppointmentsTable();
    bool createAdoptionApplicationsTable();
    bool createNotificationsTable();
    bool createDonationsTable();
    bool createAwarenessContentTable();
    bool createBadgesTable();
    bool createUserBadgesTable();
    bool createSpeciesTable();

    bool insertDefaultData();

    QSqlDatabase m_database;
    bool m_isConnected;
    QString m_databasePath;
};

#endif // DATABASEMANAGER_H
