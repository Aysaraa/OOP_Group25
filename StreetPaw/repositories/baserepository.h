#ifndef BASEREPOSITORY_H
#define BASEREPOSITORY_H

#include <QString>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include "DatabaseManager.h"

class BaseRepository
{
public:
    BaseRepository() = default;
    virtual ~BaseRepository() = default;

protected:
    QSqlDatabase& database() {
        return DatabaseManager::instance().database();
    }

    bool executeQuery(QSqlQuery& query) {
        if (!query.exec()) {
            qCritical() << "Query failed:" << query.lastError().text();
            qCritical() << "Query:" << query.lastQuery();
            return false;
        }
        return true;
    }

    void logError(const QString& operation, const QSqlError& error) {
        qCritical() << "Database error in" << operation << ":" << error.text();
    }
};

#endif // BASEREPOSITORY_H
