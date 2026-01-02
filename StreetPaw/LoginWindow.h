#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <QGraphicsDropShadowEffect>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }
QT_END_NAMESPACE

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    void clearInputs();

signals:
    void loginSuccessful(int userId, const QString& userName, const QString& userRole);

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onForgotPasswordClicked();
    void switchToLogin();
    void switchToRegister();

private:
    Ui::LoginWindow *ui;

    void setupUI();
    void setupStyles();
    void setupConnections();

    bool validateLoginInput();
    bool validateRegisterInput();
    bool authenticateUser(const QString& email, const QString& password);
    bool registerUser(const QString& name, const QString& email,
                      const QString& password, const QString& role);

    void showError(const QString& message);
    void showSuccess(const QString& message);

    int m_currentUserId;
    QString m_currentUserName;
    QString m_currentUserRole;
};

#endif // LOGINWINDOW_H
