#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include "baserepository.h"
#include "user.h"
#include <QList>
#include <optional>

class UserRepository : public BaseRepository
{
public:
    UserRepository() = default;

    bool save(const User& user);
    bool update(const User& user);
    bool remove(int id);

    std::optional<User> findById(int id);
    std::optional<User> findByEmail(const QString& email);
    QList<User> findAll();
    QList<User> findByRole(User::Role role);
    QList<User> findUnverifiedUsers();

    std::optional<User> authenticate(const QString& email, const QString& password);
    bool updatePassword(int userId, const QString& newPassword);
    bool verifyUser(int userId);
    bool deactivateUser(int userId);

    int countByRole(User::Role role);
    int countAll();

private:
    User mapToUser(const QSqlQuery& query);
};

#endif // USERREPOSITORY_H
