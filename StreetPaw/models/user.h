#ifndef USER_H
#define USER_H

#include <QString>
#include <QDateTime>

class User
{
public:
    enum class Role {
        Citizen,
        VolunteerCaretaker,
        VolunteerVet,
        Donor,
        Admin
    };

    User();
    User(int id, const QString& name, const QString& email, Role role);
    virtual ~User() = default;

    // Getters
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getEmail() const { return m_email; }
    QString getPhone() const { return m_phone; }
    Role getRole() const { return m_role; }
    QString getRoleString() const;
    bool isVerified() const { return m_isVerified; }
    bool isActive() const { return m_isActive; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    // Setters
    void setId(int id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setEmail(const QString& email) { m_email = email; }
    void setPhone(const QString& phone) { m_phone = phone; }
    void setRole(Role role) { m_role = role; }
    void setVerified(bool verified) { m_isVerified = verified; }
    void setActive(bool active) { m_isActive = active; }

    // Utility
    static Role roleFromString(const QString& roleStr);
    static QString roleToString(Role role);
    QString getFullName() const { return m_name; }

protected:
    int m_id;
    QString m_name;
    QString m_email;
    QString m_password;
    QString m_phone;
    Role m_role;
    QString m_profileImage;
    QString m_verificationDocument;
    bool m_isVerified;
    bool m_isActive;
    QDateTime m_createdAt;
    QDateTime m_updatedAt;
};

#endif // USER_H
