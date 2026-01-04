#ifndef AUTHCONTROLLER_H
#define AUTHCONTROLLER_H

#include "authservice.h"
#include "user.h"
#include <QObject>

/**
 * @brief Controller for user authentication and session management.
 *
 * Interfaces with the AuthService to handle login, registration, and
 * user session queries.
 */
class AuthController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AuthController.
   * @param parent The parent QObject (optional).
   */
  explicit AuthController(QObject *parent = nullptr);
  ~AuthController() = default;

  // Authentication
  /**
   * @brief Attempts to log a user in.
   * @param email The user's email.
   * @param password The user's password.
   * @return True if login initiated successfully (signal will confirm result).
   */
  bool login(const QString &email, const QString &password);
  void logout();
  bool isLoggedIn() const;
  bool changePassword(int userId, const QString &currentPassword,
                      const QString &newPassword);

  // Registration
  /**
   * @brief Registers a new user.
   * @param name User's full name.
   * @param email User's email.
   * @param password User's password.
   * @param role Requested role.
   * @return True if registration initiated successfully.
   */
  bool registerUser(const QString &name, const QString &email,
                    const QString &password, User::Role role);
  bool isEmailAvailable(const QString &email);

  // Current User Info
  int currentUserId() const;
  QString currentUserName() const;
  User::Role currentUserRole() const;
  QString currentUserRoleString() const;

  // Permissions
  /**
   * @brief Checks if current user can manage animals.
   * @return True if allowed.
   */
  bool canManageAnimals() const;
  bool canManageFeedingSpots() const;
  bool canManageEmergencies() const;
  bool canApproveAdoptions() const;
  bool isAdmin() const;

signals:
  /**
   * @brief Emitted when login is successful.
   * @param userId The user's ID.
   * @param userName The user's name.
   * @param role The user's role.
   */
  void loginSuccessful(int userId, const QString &userName,
                       const QString &role);
  void loginFailed(const QString &reason);
  void loggedOut();
  void registrationSuccessful();
  void registrationFailed(const QString &reason);

private:
  AuthService &m_service;
};

#endif // AUTHCONTROLLER_H
