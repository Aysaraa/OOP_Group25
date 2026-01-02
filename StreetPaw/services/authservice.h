#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <QString>
#include <optional>
#include "user.h"
#include "userrepository.h"

class AuthService
{
public:
    static AuthService& instance();

    // Authentication
    bool login(const QString& email, const QString& password);
    void logout();
    bool isLoggedIn() const;

    // Registration
    bool registerUser(const QString& name, const QString& email,
                      const QString& password, User::Role role);
    bool isEmailAvailable(const QString& email);

    // Current User
    const User& currentUser() const { return m_currentUser; }
    int currentUserId() const { return m_currentUser.getId(); }
    QString currentUserName() const { return m_currentUser.getName(); }
    User::Role currentUserRole() const { return m_currentUser.getRole(); }

    // Password Management
    bool changePassword(const QString& oldPassword, const QString& newPassword);
    bool resetPassword(const QString& email);

    // Permissions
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
    AuthService(const AuthService&) = delete;
    AuthService& operator=(const AuthService&) = delete;

    User m_currentUser;
    bool m_isLoggedIn = false;
    UserRepository m_userRepository;
};

#endif // AUTHSERVICE_H
