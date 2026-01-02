#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QCheckBox>

class AuthController;

class SettingsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsWidget(AuthController* authController, QWidget *parent = nullptr);
    ~SettingsWidget() = default;

    void setCurrentUser(int userId, const QString& userName,
                        const QString& email, const QString& role);

private slots:
    void onSaveProfileClicked();
    void onChangePasswordClicked();
    void onSoundToggled(bool checked);

private:
    void setupUI();
    void setupStyles();
    void setupConnections();
    void loadSettings();

    AuthController* m_authController;

    QLineEdit* m_nameInput;
    QLineEdit* m_emailInput;
    QLineEdit* m_phoneInput;
    QLabel* m_roleLabel;
    QPushButton* m_saveProfileBtn;

    QLineEdit* m_currentPasswordInput;
    QLineEdit* m_newPasswordInput;
    QLineEdit* m_confirmPasswordInput;
    QPushButton* m_changePasswordBtn;

    QCheckBox* m_soundEnabledCheck;

    int m_currentUserId;
    QString m_currentUserName;
    QString m_currentEmail;
    QString m_currentRole;
};

#endif // SETTINGSWIDGET_H
