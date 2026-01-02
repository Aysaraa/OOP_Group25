#include "DatabaseManager.h"
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_isConnected(false)
{
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::initialize()
{
    QString dataPath = QCoreApplication::applicationDirPath() + "/data";
    QDir dir(dataPath);

    if (!dir.exists()) {
        if (!dir.mkpath(dataPath)) {
            qCritical() << "Failed to create data directory:" << dataPath;
            return false;
        }
        qInfo() << "Data directory created:" << dataPath;
    }

    m_databasePath = dataPath + "/streetpaw.db";
    qInfo() << "Database path:" << m_databasePath;

    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(m_databasePath);

    if (!m_database.open()) {
        qCritical() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }

    qInfo() << "Database connection successful!";
    m_isConnected = true;

    if (!createTables()) {
        qCritical() << "Failed to create tables!";
        return false;
    }

    if (!insertDefaultData()) {
        qWarning() << "Failed to insert default data!";
    }

    return true;
}

bool DatabaseManager::isConnected() const
{
    return m_isConnected;
}

QSqlDatabase& DatabaseManager::database()
{
    return m_database;
}

bool DatabaseManager::executeQuery(const QString& query)
{
    QSqlQuery sqlQuery(m_database);
    if (!sqlQuery.exec(query)) {
        qCritical() << "Query error:" << sqlQuery.lastError().text();
        qCritical() << "Query:" << query;
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::executeSelectQuery(const QString& query)
{
    QSqlQuery sqlQuery(m_database);
    if (!sqlQuery.exec(query)) {
        qCritical() << "Select query error:" << sqlQuery.lastError().text();
    }
    return sqlQuery;
}

bool DatabaseManager::createTables()
{
    qInfo() << "Creating tables...";

    bool success = true;

    success &= createSpeciesTable();
    success &= createUsersTable();
    success &= createAnimalsTable();
    success &= createMedicalRecordsTable();
    success &= createFeedingSpotsTable();
    success &= createFeedingLogsTable();
    success &= createEmergencyCasesTable();
    success &= createAppointmentsTable();
    success &= createAdoptionApplicationsTable();
    success &= createNotificationsTable();
    success &= createDonationsTable();
    success &= createAwarenessContentTable();
    success &= createBadgesTable();
    success &= createUserBadgesTable();

    if (success) {
        qInfo() << "All tables created successfully!";
    }

    return success;
}

bool DatabaseManager::createSpeciesTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS species (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(50) NOT NULL UNIQUE,
            description TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createUsersTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(100) NOT NULL,
            email VARCHAR(100) NOT NULL UNIQUE,
            password VARCHAR(255) NOT NULL,
            phone VARCHAR(20),
            role VARCHAR(20) NOT NULL DEFAULT 'citizen',
            profile_image TEXT,
            verification_document TEXT,
            is_verified BOOLEAN DEFAULT 0,
            is_active BOOLEAN DEFAULT 1,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            CHECK (role IN ('citizen', 'volunteer_caretaker', 'volunteer_vet', 'donor', 'admin'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createAnimalsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS animals (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(100),
            species_id INTEGER NOT NULL,
            breed VARCHAR(100),
            age_estimate VARCHAR(50),
            gender VARCHAR(10),
            color VARCHAR(50),
            description TEXT,
            photo TEXT,
            location VARCHAR(255),
            latitude REAL,
            longitude REAL,
            status VARCHAR(30) NOT NULL DEFAULT 'needs_medical_check',
            is_neutered BOOLEAN DEFAULT 0,
            is_vaccinated BOOLEAN DEFAULT 0,
            is_adoptable BOOLEAN DEFAULT 0,
            reported_by INTEGER,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (species_id) REFERENCES species(id),
            FOREIGN KEY (reported_by) REFERENCES users(id),
            CHECK (status IN ('needs_medical_check', 'under_treatment', 'healthy', 'neutered', 'adopted', 'deceased'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createMedicalRecordsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS medical_records (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            animal_id INTEGER NOT NULL,
            vet_id INTEGER NOT NULL,
            record_type VARCHAR(30) NOT NULL,
            diagnosis TEXT,
            treatment TEXT,
            vaccination_info TEXT,
            notes TEXT,
            record_date DATETIME DEFAULT CURRENT_TIMESTAMP,
            next_checkup_date DATETIME,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (animal_id) REFERENCES animals(id) ON DELETE CASCADE,
            FOREIGN KEY (vet_id) REFERENCES users(id),
            CHECK (record_type IN ('checkup', 'vaccination', 'treatment', 'neutering', 'surgery', 'other'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createFeedingSpotsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS feeding_spots (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(100) NOT NULL,
            location VARCHAR(255) NOT NULL,
            latitude REAL,
            longitude REAL,
            description TEXT,
            photo TEXT,
            capacity INTEGER DEFAULT 10,
            caretaker_id INTEGER NOT NULL,
            is_active BOOLEAN DEFAULT 1,
            last_feeding_time DATETIME,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (caretaker_id) REFERENCES users(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createFeedingLogsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS feeding_logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            feeding_spot_id INTEGER NOT NULL,
            caretaker_id INTEGER NOT NULL,
            animal_id INTEGER,
            food_type VARCHAR(100),
            food_amount VARCHAR(50),
            water_provided BOOLEAN DEFAULT 1,
            notes TEXT,
            photo TEXT,
            feeding_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (feeding_spot_id) REFERENCES feeding_spots(id) ON DELETE CASCADE,
            FOREIGN KEY (caretaker_id) REFERENCES users(id),
            FOREIGN KEY (animal_id) REFERENCES animals(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createEmergencyCasesTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS emergency_cases (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            animal_id INTEGER,
            reporter_id INTEGER NOT NULL,
            assigned_vet_id INTEGER,
            title VARCHAR(200) NOT NULL,
            description TEXT NOT NULL,
            location VARCHAR(255),
            latitude REAL,
            longitude REAL,
            photo TEXT,
            severity VARCHAR(20) NOT NULL DEFAULT 'medium',
            status VARCHAR(20) NOT NULL DEFAULT 'open',
            resolution_notes TEXT,
            reported_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            assigned_at DATETIME,
            resolved_at DATETIME,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (animal_id) REFERENCES animals(id),
            FOREIGN KEY (reporter_id) REFERENCES users(id),
            FOREIGN KEY (assigned_vet_id) REFERENCES users(id),
            CHECK (severity IN ('low', 'medium', 'high', 'critical')),
            CHECK (status IN ('open', 'assigned', 'in_progress', 'resolved', 'closed'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createAppointmentsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS appointments (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            animal_id INTEGER NOT NULL,
            vet_id INTEGER NOT NULL,
            caretaker_id INTEGER,
            appointment_type VARCHAR(30) NOT NULL,
            scheduled_time DATETIME NOT NULL,
            duration_minutes INTEGER DEFAULT 30,
            location VARCHAR(255),
            notes TEXT,
            status VARCHAR(20) NOT NULL DEFAULT 'scheduled',
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (animal_id) REFERENCES animals(id),
            FOREIGN KEY (vet_id) REFERENCES users(id),
            FOREIGN KEY (caretaker_id) REFERENCES users(id),
            CHECK (appointment_type IN ('checkup', 'vaccination', 'neutering', 'treatment', 'surgery', 'followup')),
            CHECK (status IN ('scheduled', 'confirmed', 'completed', 'cancelled', 'no_show'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createAdoptionApplicationsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS adoption_applications (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            animal_id INTEGER NOT NULL,
            applicant_id INTEGER NOT NULL,
            reviewed_by INTEGER,
            applicant_info TEXT,
            home_environment TEXT,
            experience_with_pets TEXT,
            reason_for_adoption TEXT,
            status VARCHAR(20) NOT NULL DEFAULT 'pending',
            admin_notes TEXT,
            applied_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            reviewed_at DATETIME,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (animal_id) REFERENCES animals(id),
            FOREIGN KEY (applicant_id) REFERENCES users(id),
            FOREIGN KEY (reviewed_by) REFERENCES users(id),
            CHECK (status IN ('pending', 'under_review', 'approved', 'rejected', 'withdrawn'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createNotificationsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS notifications (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            title VARCHAR(200) NOT NULL,
            message TEXT NOT NULL,
            type VARCHAR(30) NOT NULL DEFAULT 'info',
            related_entity_type VARCHAR(30),
            related_entity_id INTEGER,
            is_read BOOLEAN DEFAULT 0,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
            CHECK (type IN ('info', 'warning', 'success', 'error', 'reminder', 'emergency'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createDonationsTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS donations (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            donor_id INTEGER NOT NULL,
            amount REAL NOT NULL,
            currency VARCHAR(10) DEFAULT 'USD',
            donation_type VARCHAR(30) NOT NULL DEFAULT 'general',
            target_entity_type VARCHAR(30),
            target_entity_id INTEGER,
            message TEXT,
            is_anonymous BOOLEAN DEFAULT 0,
            payment_method VARCHAR(30),
            transaction_id VARCHAR(100),
            status VARCHAR(20) NOT NULL DEFAULT 'completed',
            donated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (donor_id) REFERENCES users(id),
            CHECK (donation_type IN ('general', 'medical', 'food', 'shelter', 'specific_animal')),
            CHECK (status IN ('pending', 'completed', 'failed', 'refunded'))
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createAwarenessContentTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS awareness_content (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title VARCHAR(200) NOT NULL,
            content TEXT NOT NULL,
            category VARCHAR(50) NOT NULL,
            image TEXT,
            author_id INTEGER,
            view_count INTEGER DEFAULT 0,
            is_published BOOLEAN DEFAULT 1,
            published_at DATETIME,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (author_id) REFERENCES users(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createBadgesTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS badges (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(100) NOT NULL UNIQUE,
            icon TEXT,
            description TEXT,
            category VARCHAR(50),
            points_required INTEGER DEFAULT 0,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createUserBadgesTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS user_badges (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            badge_id INTEGER NOT NULL,
            earned_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
            FOREIGN KEY (badge_id) REFERENCES badges(id) ON DELETE CASCADE,
            UNIQUE (user_id, badge_id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::insertDefaultData()
{
    // Insert default species
    QSqlQuery checkQuery = executeSelectQuery("SELECT COUNT(*) FROM species");
    if (checkQuery.next() && checkQuery.value(0).toInt() == 0) {
        executeQuery("INSERT INTO species (name, description) VALUES ('Cat', 'Domestic cat')");
        executeQuery("INSERT INTO species (name, description) VALUES ('Dog', 'Domestic dog')");
        qInfo() << "Default species inserted.";
    }

    // Insert default admin user
    checkQuery = executeSelectQuery("SELECT COUNT(*) FROM users WHERE role = 'admin'");
    if (checkQuery.next() && checkQuery.value(0).toInt() == 0) {
        executeQuery(R"(
            INSERT INTO users (name, email, password, role, is_verified, is_active)
            VALUES ('Admin', 'admin@streetpaw.com', 'admin123', 'admin', 1, 1)
        )");
        qInfo() << "Default admin user created. (admin@streetpaw.com / admin123)";
    }

    // Insert default badges
    checkQuery = executeSelectQuery("SELECT COUNT(*) FROM badges");
    if (checkQuery.next() && checkQuery.value(0).toInt() == 0) {
        executeQuery("INSERT INTO badges (name, description, category) VALUES ('First Feeding', 'Completed your first feeding log!', 'feeding')");
        executeQuery("INSERT INTO badges (name, description, category) VALUES ('Animal Friend', 'Fed 10 animals!', 'feeding')");
        executeQuery("INSERT INTO badges (name, description, category) VALUES ('Hero', 'Reported an emergency case!', 'emergency')");
        executeQuery("INSERT INTO badges (name, description, category) VALUES ('Knowledge Seeker', 'Read all awareness content!', 'awareness')");
        qInfo() << "Default badges inserted.";
    }

    return true;
}
