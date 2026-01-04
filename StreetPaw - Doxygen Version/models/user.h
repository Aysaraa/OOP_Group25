#ifndef USER_H
#define USER_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents a user of the application.
 *
 * Stores user details, roles, and authentication information.
 */
class User {
public:
  /**
   * @brief The role of the user in the system.
   */
  enum class Role {
    Citizen,            ///< Regular citizen user.
    VolunteerCaretaker, ///< Volunteer who feeds/cares for animals.
    VolunteerVet,       ///< Volunteer veterinarian.
    Donor,              ///< Financial donor.
    Admin               ///< System administrator.
  };

  /** @brief Default constructor. */
  User();
  /**
   * @brief Constructs a user.
   * @param id The user ID.
   * @param name The user's full name.
   * @param email The user's email address.
   * @param role The user's role.
   */
  User(int id, const QString &name, const QString &email, Role role);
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
  void setName(const QString &name) { m_name = name; }
  void setEmail(const QString &email) { m_email = email; }
  void setPhone(const QString &phone) { m_phone = phone; }
  void setRole(Role role) { m_role = role; }
  void setVerified(bool verified) { m_isVerified = verified; }
  void setActive(bool active) { m_isActive = active; }

  // Utility
  static Role roleFromString(const QString &roleStr);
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
