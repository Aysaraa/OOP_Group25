#ifndef NOTIFICATIONCONTROLLER_H
#define NOTIFICATIONCONTROLLER_H

#include <QObject>
#include "notification.h"

class NotificationController : public QObject
{
    Q_OBJECT

public:
    explicit NotificationController(QObject *parent = nullptr);
    ~NotificationController() = default;

    // For UI
    QList<Notification> getNotifications(int limit = 20);
    QList<Notification> getUnreadNotifications();
    int getUnreadCount();

    // Actions
    bool markAsRead(int notificationId);
    bool markAllAsRead();

    // Create (called from other controllers)
    void notifyEmergencyReported(int emergencyId, const QString& location);
    void notifyEmergencyAssigned(int vetUserId, int emergencyId, const QString& animalName);
    void notifyAdoptionApproved(int applicantId, int applicationId, const QString& animalName);
    void notifyAdoptionRejected(int applicantId, int applicationId, const QString& animalName);

    void setCurrentUserId(int userId) { m_currentUserId = userId; }
    int getCurrentUserId() const { return m_currentUserId; }

signals:
    void notificationReceived(const Notification& notification);
    void unreadCountChanged(int count);

private slots:
    void onNotificationCreated(int userId, const Notification& notification);
    void onUnreadCountChanged(int userId, int count);

private:
    int m_currentUserId;
    void connectToService();
};

#endif // NOTIFICATIONCONTROLLER_H
