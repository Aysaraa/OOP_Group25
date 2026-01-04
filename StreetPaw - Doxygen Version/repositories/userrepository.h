#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include "baserepository.h"
#include "user.h"
#include <QList>
#include <optional>

/**
 * @brief Repository for managing User accounts.
 *
 * Handles user authentication, registration, profile updates, and verification.
 */
class UserRepository : public BaseRepository {
public:
  UserRepository() = default;

  /**
   * @brief Saves a new user or updates an existing one.
   * @param user The user data.
   * @return True if unique constraints are met and save is successful.
   */
  bool save(const User &user);
  bool update(const User &user);
  bool remove(int id);

  /**
   * @brief Finds a user by their unique ID.
   * @param id The user ID.
   * @return An optional containing the User if found.
   */
  std::optional<User> findById(int id);
  std::optional<User> findByEmail(const QString &email);
  QList<User> findAll();
  QList<User> findByRole(User::Role role);
  QList<User> findUnverifiedUsers();

  /**
   * @brief Authenticates a user with email and password.
   * @param email The user's email.
   * @param password The user's plain text password.
   * @return An optional User object if authentication succeeds.
   */
  std::optional<User> authenticate(const QString &email,
                                   const QString &password);
  bool updatePassword(int userId, const QString &newPassword);
  bool verifyUser(int userId);
  bool deactivateUser(int userId);

  int countByRole(User::Role role);
  int countAll();

private:
  User mapToUser(const QSqlQuery &query);
};

#endif // USERREPOSITORY_H
