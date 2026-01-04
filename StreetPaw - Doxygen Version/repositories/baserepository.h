/**
 * @file baserepository.h
 * @brief Definition of the BaseRepository class.
 */

#ifndef BASEREPOSITORY_H
#define BASEREPOSITORY_H

#include "DatabaseManager.h"
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QString>

/**
 * @brief Base class for all repository classes.
 *
 * Provides common database access methods and error logging functionality
 * to ensure consistent data handling across the application.
 */
class BaseRepository {
public:
  BaseRepository() = default;
  virtual ~BaseRepository() = default;

protected:
  /**
   * @brief Accesses the singleton database instance.
   * @return Reference to the active QSqlDatabase.
   */
  QSqlDatabase &database() { return DatabaseManager::instance().database(); }

  /**
   * @brief Executes a QSqlQuery and logs potential errors.
   * @param query The query object to execute.
   * @return True if execution was successful, false otherwise.
   */
  bool executeQuery(QSqlQuery &query) {
    if (!query.exec()) {
      qCritical() << "Query failed:" << query.lastError().text();
      qCritical() << "Query:" << query.lastQuery();
      return false;
    }
    return true;
  }

  /**
   * @brief Logs database errors with context.
   * @param operation The operation where the error occurred.
   * @param error The QSqlError object containing details.
   */
  void logError(const QString &operation, const QSqlError &error) {
    qCritical() << "Database error in" << operation << ":" << error.text();
  }
};

#endif // BASEREPOSITORY_H
