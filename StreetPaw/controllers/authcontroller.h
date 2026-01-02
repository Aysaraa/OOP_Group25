#ifndef AUTHCONTROLLER_H
#define AUTHCONTROLLER_H

#include <QObject>
#include "user.h"
#include "authservice.h"

class AuthController : public QObject
{
    Q_OBJECT

public:
    explicit AuthController(QObject *parent = nullptr);
    ~AuthController() = default;

    // Authentication
    bool login(const QString& email, const QString& password);
    void logout();
    bool isLoggedIn() const;
    bool changePassword(int userId, const QString& currentPassword, const QString& newPassword);

    // Registration
    bool registerUser(const QString& name, const QString& email,
                      const QString& password, User::Role role);
    bool isEmailAvailable(const QString& email);

    // Current User Info
    int currentUserId() const;
    QString currentUserName() const;
    User::Role currentUserRole() const;
    QString currentUserRoleString() const;

    // Permissions
    bool canManageAnimals() const;
    bool canManageFeedingSpots() const;
    bool canManageEmergencies() const;
    bool canApproveAdoptions() const;
    bool isAdmin() const;

signals:
    void loginSuccessful(int userId, const QString& userName, const QString& role);
    void loginFailed(const QString& reason);
    void loggedOut();
    void registrationSuccessful();
    void registrationFailed(const QString& reason);

private:
    AuthService& m_service;
};

#endif // AUTHCONTROLLER_H
