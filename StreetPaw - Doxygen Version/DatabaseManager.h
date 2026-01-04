#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

/**
 * @brief Manages database connections and operations.
 *
 * This singleton class handles the initialization, connection, and
 * execution of queries for the SQLite database.
 */
class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief Gets the singleton instance of DatabaseManager.
     * @return Reference to the DatabaseManager instance.
     */
    static DatabaseManager& instance();

    /**
     * @brief Initializes the database connection and tables.
     * @return True if initialization is successful, false otherwise.
     */
    bool initialize();
    /**
     * @brief Checks if the database is connected.
     * @return True if connected, false otherwise.
     */
    bool isConnected() const;
    /**
     * @brief Gets the underlying QSqlDatabase object.
     * @return Reference to the QSqlDatabase object.
     */
    QSqlDatabase& database();

    /**
     * @brief Executes a non-select SQL query (INSERT, UPDATE, DELETE).
     * @param query The SQL query string to execute.
     * @return True if the query executed successfully, false otherwise.
     */
    bool executeQuery(const QString& query);
    /**
     * @brief Executes a SELECT SQL query.
     * @param query The SQL query string to execute.
     * @return QSqlQuery object containing the results.
     */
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
