#include "authservice.h"
#include <QDebug>

AuthService& AuthService::instance()
{
    static AuthService instance;
    return instance;
}

bool AuthService::login(const QString& email, const QString& password)
{
    auto user = m_userRepository.authenticate(email, password);

    if (user.has_value()) {
        m_currentUser = user.value();
        m_isLoggedIn = true;
        qInfo() << "User logged in:" << m_currentUser.getName()
                << "(" << m_currentUser.getRoleString() << ")";
        return true;
    }

    qWarning() << "Login failed for email:" << email;
    return false;
}

void AuthService::logout()
{
    qInfo() << "User logged out:" << m_currentUser.getName();
    m_currentUser = User();
    m_isLoggedIn = false;
}

bool AuthService::isLoggedIn() const
{
    return m_isLoggedIn;
}

bool AuthService::registerUser(const QString& name, const QString& email,
                               const QString& password, User::Role role)
{
    if (!isEmailAvailable(email)) {
        qWarning() << "Email already exists:" << email;
        return false;
    }

    User newUser;
    newUser.setName(name);
    newUser.setEmail(email);
    newUser.setRole(role);

    // Citizens and donors are auto-verified
    bool autoVerify = (role == User::Role::Citizen || role == User::Role::Donor);
    newUser.setVerified(autoVerify);
    newUser.setActive(true);

    if (m_userRepository.save(newUser)) {
        // Update password separately
        auto savedUser = m_userRepository.findByEmail(email);
        if (savedUser.has_value()) {
            m_userRepository.updatePassword(savedUser->getId(), password);
        }
        qInfo() << "New user registered:" << name << "(" << User::roleToString(role) << ")";
        return true;
    }

    return false;
}

bool AuthService::isEmailAvailable(const QString& email)
{
    auto user = m_userRepository.findByEmail(email);
    return !user.has_value();
}

bool AuthService::changePassword(const QString& oldPassword, const QString& newPassword)
{
    if (!m_isLoggedIn) return false;

    // Verify old password
    auto user = m_userRepository.authenticate(m_currentUser.getEmail(), oldPassword);
    if (!user.has_value()) {
        qWarning() << "Old password verification failed";
        return false;
    }

    return m_userRepository.updatePassword(m_currentUser.getId(), newPassword);
}

bool AuthService::resetPassword(const QString& email)
{
    auto user = m_userRepository.findByEmail(email);
    if (!user.has_value()) {
        return false;
    }

    // In a real app, this would send an email
    // For now, just reset to a default password
    return m_userRepository.updatePassword(user->getId(), "reset123");
}

bool AuthService::canManageAnimals() const
{
    if (!m_isLoggedIn) return false;
    return m_currentUser.getRole() == User::Role::Admin ||
           m_currentUser.getRole() == User::Role::VolunteerCaretaker ||
           m_currentUser.getRole() == User::Role::VolunteerVet;
}

bool AuthService::canManageFeedingSpots() const
{
    if (!m_isLoggedIn) return false;
    return m_currentUser.getRole() == User::Role::Admin ||
           m_currentUser.getRole() == User::Role::VolunteerCaretaker;
}

bool AuthService::canManageEmergencies() const
{
    if (!m_isLoggedIn) return false;
    return m_currentUser.getRole() == User::Role::Admin ||
           m_currentUser.getRole() == User::Role::VolunteerVet ||
           m_currentUser.getRole() == User::Role::VolunteerCaretaker;
}

bool AuthService::canApproveAdoptions() const
{
    if (!m_isLoggedIn) return false;
    return m_currentUser.getRole() == User::Role::Admin;
}

bool AuthService::canManageUsers() const
{
    if (!m_isLoggedIn) return false;
    return m_currentUser.getRole() == User::Role::Admin;
}

bool AuthService::isAdmin() const
{
    return m_isLoggedIn && m_currentUser.getRole() == User::Role::Admin;
}

bool AuthService::isVet() const
{
    return m_isLoggedIn && m_currentUser.getRole() == User::Role::VolunteerVet;
}

bool AuthService::isCaretaker() const
{
    return m_isLoggedIn && m_currentUser.getRole() == User::Role::VolunteerCaretaker;
}
