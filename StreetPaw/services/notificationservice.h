#ifndef NOTIFICATIONSERVICE_H
#define NOTIFICATIONSERVICE_H

#include "notification.h"
#include <QList>
#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>

class NotificationService : public QObject
{
    Q_OBJECT

public:
    static NotificationService& instance();

    QList<Notification> getNotificationsForUser(int userId, int limit = 50);
    QList<Notification> getUnreadNotificationsForUser(int userId);
    int getUnreadCount(int userId);

    bool markAsRead(int notificationId);
    bool markAllAsRead(int userId);

    int createNotification(int userId, const QString& title, const QString& message,
                           Notification::Type type = Notification::Type::Info);

    int notifyEmergencyReported(int userId, int emergencyId, const QString& location);
    int notifyEmergencyAssigned(int userId, int emergencyId, const QString& animalName);
    int notifyEmergencyResolved(int userId, int emergencyId);
    int notifyAdoptionSubmitted(int userId, int applicationId, const QString& animalName);
    int notifyAdoptionApproved(int userId, int applicationId, const QString& animalName);
    int notifyAdoptionRejected(int userId, int applicationId, const QString& animalName);
    int notifyFeedingLogged(int userId, const QString& spotName);
    int notifyAnimalRegistered(int userId, const QString& animalName);

    void setSoundEnabled(bool enabled) { m_soundEnabled = enabled; }
    bool isSoundEnabled() const { return m_soundEnabled; }

    void playNotificationSound(int times = 1);

    bool cleanupOldNotifications(int daysOld = 30);

signals:
    void notificationCreated(int userId, const Notification& notification);
    void unreadCountChanged(int userId, int count);

private:
    NotificationService();
    ~NotificationService() = default;

    int createAndEmit(int userId, const QString& title, const QString& message,
                      Notification::Type type, const QString& entityType = "", int entityId = -1);
    void initializeSound();

    QMediaPlayer* m_player;
    QAudioOutput* m_audioOutput;
    bool m_soundEnabled;
    bool m_soundInitialized;
};

#endif // NOTIFICATIONSERVICE_H
