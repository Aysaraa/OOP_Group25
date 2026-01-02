#include "userrepository.h"
#include <QSqlQuery>
#include <QVariant>

bool UserRepository::save(const User& user)
{
    QSqlQuery query(database());
    query.prepare(R"(
        INSERT INTO users (name, email, password, phone, role, is_verified, is_active)
        VALUES (:name, :email, :password, :phone, :role, :verified, :active)
    )");
    query.bindValue(":name", user.getName());
    query.bindValue(":email", user.getEmail());
    query.bindValue(":password", "");
    query.bindValue(":phone", user.getPhone());
    query.bindValue(":role", User::roleToString(user.getRole()));
    query.bindValue(":verified", user.isVerified() ? 1 : 0);
    query.bindValue(":active", user.isActive() ? 1 : 0);

    return executeQuery(query);
}

bool UserRepository::update(const User& user)
{
    QSqlQuery query(database());
    query.prepare(R"(
        UPDATE users SET
            name = :name,
            email = :email,
            phone = :phone,
            role = :role,
            is_verified = :verified,
            is_active = :active,
            updated_at = CURRENT_TIMESTAMP
        WHERE id = :id
    )");
    query.bindValue(":id", user.getId());
    query.bindValue(":name", user.getName());
    query.bindValue(":email", user.getEmail());
    query.bindValue(":phone", user.getPhone());
    query.bindValue(":role", User::roleToString(user.getRole()));
    query.bindValue(":verified", user.isVerified() ? 1 : 0);
    query.bindValue(":active", user.isActive() ? 1 : 0);

    return executeQuery(query);
}

bool UserRepository::remove(int id)
{
    QSqlQuery query(database());
    query.prepare("DELETE FROM users WHERE id = :id");
    query.bindValue(":id", id);
    return executeQuery(query);
}

std::optional<User> UserRepository::findById(int id)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users WHERE id = :id");
    query.bindValue(":id", id);

    if (executeQuery(query) && query.next()) {
        return mapToUser(query);
    }
    return std::nullopt;
}

std::optional<User> UserRepository::findByEmail(const QString& email)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users WHERE email = :email");
    query.bindValue(":email", email);

    if (executeQuery(query) && query.next()) {
        return mapToUser(query);
    }
    return std::nullopt;
}

QList<User> UserRepository::findAll()
{
    QList<User> users;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users ORDER BY name");

    if (executeQuery(query)) {
        while (query.next()) {
            users.append(mapToUser(query));
        }
    }
    return users;
}

QList<User> UserRepository::findByRole(User::Role role)
{
    QList<User> users;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users WHERE role = :role ORDER BY name");
    query.bindValue(":role", User::roleToString(role));

    if (executeQuery(query)) {
        while (query.next()) {
            users.append(mapToUser(query));
        }
    }
    return users;
}

QList<User> UserRepository::findUnverifiedUsers()
{
    QList<User> users;
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users WHERE is_verified = 0 AND is_active = 1 ORDER BY created_at");

    if (executeQuery(query)) {
        while (query.next()) {
            users.append(mapToUser(query));
        }
    }
    return users;
}

std::optional<User> UserRepository::authenticate(const QString& email, const QString& password)
{
    QSqlQuery query(database());
    query.prepare("SELECT * FROM users WHERE email = :email AND password = :password AND is_active = 1");
    query.bindValue(":email", email);
    query.bindValue(":password", password);

    if (executeQuery(query) && query.next()) {
        return mapToUser(query);
    }
    return std::nullopt;
}

bool UserRepository::updatePassword(int userId, const QString& newPassword)
{
    QSqlQuery query(database());
    query.prepare("UPDATE users SET password = :password, updated_at = CURRENT_TIMESTAMP WHERE id = :id");
    query.bindValue(":id", userId);
    query.bindValue(":password", newPassword);
    return executeQuery(query);
}

bool UserRepository::verifyUser(int userId)
{
    QSqlQuery query(database());
    query.prepare("UPDATE users SET is_verified = 1, updated_at = CURRENT_TIMESTAMP WHERE id = :id");
    query.bindValue(":id", userId);
    return executeQuery(query);
}

bool UserRepository::deactivateUser(int userId)
{
    QSqlQuery query(database());
    query.prepare("UPDATE users SET is_active = 0, updated_at = CURRENT_TIMESTAMP WHERE id = :id");
    query.bindValue(":id", userId);
    return executeQuery(query);
}

int UserRepository::countByRole(User::Role role)
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM users WHERE role = :role AND is_active = 1");
    query.bindValue(":role", User::roleToString(role));

    if (executeQuery(query) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int UserRepository::countAll()
{
    QSqlQuery query(database());
    query.prepare("SELECT COUNT(*) FROM users WHERE is_active = 1");

    if (executeQuery(query) && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

User UserRepository::mapToUser(const QSqlQuery& query)
{
    User user;
    user.setId(query.value("id").toInt());
    user.setName(query.value("name").toString());
    user.setEmail(query.value("email").toString());
    user.setPhone(query.value("phone").toString());
    user.setRole(User::roleFromString(query.value("role").toString()));
    user.setVerified(query.value("is_verified").toBool());
    user.setActive(query.value("is_active").toBool());
    return user;
}
