/**
 * @file user.cpp
 * @brief Implementation of the User class.
 */

#include "user.h"

User::User()
    : m_id(-1), m_role(Role::Citizen), m_isVerified(false), m_isActive(true) {}

User::User(int id, const QString &name, const QString &email, Role role)
    : m_id(id), m_name(name), m_email(email), m_role(role), m_isVerified(false),
      m_isActive(true) {}

QString User::getRoleString() const { return roleToString(m_role); }

User::Role User::roleFromString(const QString &roleStr) {
  if (roleStr == "citizen")
    return Role::Citizen;
  if (roleStr == "volunteer_caretaker")
    return Role::VolunteerCaretaker;
  if (roleStr == "volunteer_vet")
    return Role::VolunteerVet;
  if (roleStr == "donor")
    return Role::Donor;
  if (roleStr == "admin")
    return Role::Admin;
  return Role::Citizen;
}

QString User::roleToString(Role role) {
  switch (role) {
  case Role::Citizen:
    return "citizen";
  case Role::VolunteerCaretaker:
    return "volunteer_caretaker";
  case Role::VolunteerVet:
    return "volunteer_vet";
  case Role::Donor:
    return "donor";
  case Role::Admin:
    return "admin";
  }
  return "citizen";
}
