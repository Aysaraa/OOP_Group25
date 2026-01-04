#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>

class AuthController;

/**
 * @brief Widget for user settings.
 *
 * Allows users to update their profile, change password, and
 * configure application settings.
 */
class SettingsWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the SettingsWidget.
   * @param authController The authentication controller.
   * @param parent The parent widget.
   */
  explicit SettingsWidget(AuthController *authController,
                          QWidget *parent = nullptr);
  ~SettingsWidget() = default;

  /**
   * @brief Sets the current user's details.
   * @param userId The user ID.
   * @param userName The user's name.
   * @param email The user's email.
   * @param role The user's role.
   */
  void setCurrentUser(int userId, const QString &userName, const QString &email,
                      const QString &role);

private slots:
  void onSaveProfileClicked();
  void onChangePasswordClicked();
  void onSoundToggled(bool checked);

private:
  void setupUI();
  void setupStyles();
  void setupConnections();
  void loadSettings();

  AuthController *m_authController;

  QLineEdit *m_nameInput;
  QLineEdit *m_emailInput;
  QLineEdit *m_phoneInput;
  QLabel *m_roleLabel;
  QPushButton *m_saveProfileBtn;

  QLineEdit *m_currentPasswordInput;
  QLineEdit *m_newPasswordInput;
  QLineEdit *m_confirmPasswordInput;
  QPushButton *m_changePasswordBtn;

  QCheckBox *m_soundEnabledCheck;

  int m_currentUserId;
  QString m_currentUserName;
  QString m_currentEmail;
  QString m_currentRole;
};

#endif // SETTINGSWIDGET_H
