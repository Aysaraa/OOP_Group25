#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QMenu>
#include <QPushButton>
#include <QWidgetAction>

#include "notification.h"

// Forward declarations
class AnimalController;
class FeedingController;
class EmergencyController;
class AdoptionController;
class AuthController;
class DashboardController;
class NotificationController;

class AnimalsWidget;
class FeedingWidget;
class EmergencyWidget;
class AdoptionWidget;
class SettingsWidget;
class AwarenessWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief The main application window.
 *
 * This class manages the main user interface, navigation between different
 * pages (Dashboard, Animals, Feeding, etc.), and overall application state.
 */
class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  /**
   * @brief Constructor for MainWindow.
   * @param parent The parent widget (optional).
   */
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

  /**
   * @brief Sets the currently logged-in user.
   * @param userId The ID of the user.
   * @param userName The name of the user.
   * @param userRole The role of the user (e.g., Admin, User).
   */
  void setCurrentUser(int userId, const QString &userName,
                      const QString &userRole);

signals:
  /**
   * @brief Signal emitted when the user requests to log out.
   */
  void logoutRequested();

private slots:
  /** @brief Navigates to the Dashboard page. */
  void onDashboardClicked();
  /** @brief Navigates to the Animals page. */
  void onAnimalsClicked();
  /** @brief Navigates to the Feeding page. */
  void onFeedingClicked();
  /** @brief Navigates to the Emergency page. */
  void onEmergencyClicked();
  /** @brief Navigates to the Adoption page. */
  void onAdoptionClicked();
  /** @brief Navigates to the Awareness page. */
  void onAwarenessClicked();
  /** @brief Navigates to the Settings page. */
  void onSettingsClicked();
  /** @brief Handles the logout action. */
  void onLogoutClicked();

  void refreshDashboard();

  // Notification slots
  /** @brief Handles notification bell click to show/hide notifications. */
  void onNotificationBellClicked();
  /** @brief Handles click on a specific notification item. */
  void onNotificationItemClicked(QListWidgetItem *item);
  /** @brief Handles click on "Mark All as Read". */
  void onMarkAllReadClicked();
  void onNotificationReceived(const Notification &notification);
  void onUnreadCountChanged(int count);

private:
  Ui::MainWindow *ui;

  void setupUI();
  void setupStyles();
  void setupConnections();
  void setupControllers();
  void setupPages();
  void setupDashboard();
  void setupNotificationBell();
  void updateSidebarForRole();
  void setActiveButton(QPushButton *button);

  QWidget *createStatCard(const QString &title, const QString &value,
                          const QString &icon, const QString &color);
  void updateDashboardStats();
  void updateNotificationBadge(int count);
  void refreshNotificationList();

  // Controllers
  AnimalController *m_animalController;
  FeedingController *m_feedingController;
  EmergencyController *m_emergencyController;
  AdoptionController *m_adoptionController;
  AuthController *m_authController;
  DashboardController *m_dashboardController;
  NotificationController *m_notificationController;

  // Page Widgets
  AnimalsWidget *m_animalsWidget;
  FeedingWidget *m_feedingWidget;
  EmergencyWidget *m_emergencyWidget;
  AdoptionWidget *m_adoptionWidget;
  SettingsWidget *m_settingsWidget;
  AwarenessWidget *m_awarenessWidget;

  // Notification UI
  QPushButton *m_notificationBtn;
  QLabel *m_notificationBadge;
  QMenu *m_notificationMenu;
  QListWidget *m_notificationList;

  // User info
  int m_userId;
  QString m_userName;
  QString m_userRole;

  QPushButton *m_activeButton;

  // Dashboard stat labels
  QLabel *m_totalAnimalsLabel;
  QLabel *m_catsLabel;
  QLabel *m_dogsLabel;
  QLabel *m_adoptableLabel;
  QLabel *m_feedingSpotsLabel;
  QLabel *m_feedingsTodayLabel;
  QLabel *m_openEmergenciesLabel;
  QLabel *m_criticalLabel;
};

#endif // MAINWINDOW_H
