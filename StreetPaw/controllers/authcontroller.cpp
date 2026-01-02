#include "authcontroller.h"
#include "userrepository.h"
#include <QDebug>

AuthController::AuthController(QObject *parent)
    : QObject(parent)
    , m_service(AuthService::instance())
{
}

bool AuthController::login(const QString& email, const QString& password)
{
    bool success = m_service.login(email, password);
    if (success) {
        qInfo() << "[AuthController] Login successful for:" << email;
        emit loginSuccessful(
            m_service.currentUserId(),
            m_service.currentUserName(),
            User::roleToString(m_service.currentUserRole())
            );
    } else {
        qWarning() << "[AuthController] Login failed for:" << email;
        emit loginFailed("Invalid email or password");
    }
    return success;
}

void AuthController::logout()
{
    qInfo() << "[AuthController] User logged out:" << m_service.currentUserName();
    m_service.logout();
    emit loggedOut();
}

bool AuthController::isLoggedIn() const
{
    return m_service.isLoggedIn();
}

bool AuthController::changePassword(int userId, const QString& currentPassword, const QString& newPassword)
{
    UserRepository userRepo;

    auto user = userRepo.findById(userId);
    if (!user.has_value()) {
        qWarning() << "[AuthController] Change password failed: user not found";
        return false;
    }

    auto authResult = userRepo.authenticate(user->getEmail(), currentPassword);
    if (!authResult.has_value()) {
        qWarning() << "[AuthController] Change password failed: current password incorrect";
        return false;
    }

    bool success = userRepo.updatePassword(userId, newPassword);
    if (success) {
        qInfo() << "[AuthController] Password changed for user:" << userId;
    }
    return success;
}

bool AuthController::registerUser(const QString& name, const QString& email,
                                  const QString& password, User::Role role)
{
    if (!isEmailAvailable(email)) {
        emit registrationFailed("Email already exists");
        return false;
    }

    bool success = m_service.registerUser(name, email, password, role);
    if (success) {
        qInfo() << "[AuthController] Registration successful for:" << email;
        emit registrationSuccessful();
    } else {
        qWarning() << "[AuthController] Registration failed for:" << email;
        emit registrationFailed("Registration failed. Please try again.");
    }
    return success;
}

bool AuthController::isEmailAvailable(const QString& email)
{
    return m_service.isEmailAvailable(email);
}

int AuthController::currentUserId() const
{
    return m_service.currentUserId();
}

QString AuthController::currentUserName() const
{
    return m_service.currentUserName();
}

User::Role AuthController::currentUserRole() const
{
    return m_service.currentUserRole();
}

QString AuthController::currentUserRoleString() const
{
    return User::roleToString(m_service.currentUserRole());
}

bool AuthController::canManageAnimals() const
{
    return m_service.canManageAnimals();
}

bool AuthController::canManageFeedingSpots() const
{
    return m_service.canManageFeedingSpots();
}

bool AuthController::canManageEmergencies() const
{
    return m_service.canManageEmergencies();
}

bool AuthController::canApproveAdoptions() const
{
    return m_service.canApproveAdoptions();
}

bool AuthController::isAdmin() const
{
    return m_service.isAdmin();
}
