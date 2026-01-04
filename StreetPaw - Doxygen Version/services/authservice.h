#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "user.h"
#include "userrepository.h"
#include <QString>
#include <optional>

/**
 * @brief Service class for user authentication and authorization.
 *
 * Handles login, logout, registration, and permission checks for the current
 * user.
 */
class AuthService {
public:
  /**
   * @brief Gets the singleton instance of AuthService.
   * @return Reference to the singleton instance.
   */
  static AuthService &instance();

  // Authentication
  /**
   * @brief Logs a user in.
   * @param email The user's email address.
   * @param password The user's password.
   * @return True if login is successful, false otherwise.
   */
  bool login(const QString &email, const QString &password);
  void logout();
  bool isLoggedIn() const;

  // Registration
  /**
   * @brief Registers a new user.
   * @param name The user's full name.
   * @param email The user's email address.
   * @param password The user's desired password.
   * @param role The role the user is requesting.
   * @return True if registration is successful, false otherwise.
   */
  bool registerUser(const QString &name, const QString &email,
                    const QString &password, User::Role role);
  bool isEmailAvailable(const QString &email);

  // Current User
  const User &currentUser() const { return m_currentUser; }
  int currentUserId() const { return m_currentUser.getId(); }
  QString currentUserName() const { return m_currentUser.getName(); }
  User::Role currentUserRole() const { return m_currentUser.getRole(); }

  // Password Management
  bool changePassword(const QString &oldPassword, const QString &newPassword);
  bool resetPassword(const QString &email);

  // Permissions
  /**
   * @brief Checks if the current user can manage animals.
   * @return True if authorized, false otherwise.
   */
  bool canManageAnimals() const;
  bool canManageFeedingSpots() const;
  bool canManageEmergencies() const;
  bool canApproveAdoptions() const;
  bool canManageUsers() const;
  bool isAdmin() const;
  bool isVet() const;
  bool isCaretaker() const;

private:
  AuthService() = default;
  ~AuthService() = default;
  AuthService(const AuthService &) = delete;
  AuthService &operator=(const AuthService &) = delete;

  User m_currentUser;
  bool m_isLoggedIn = false;
  UserRepository m_userRepository;
};

#endif // AUTHSERVICE_H
