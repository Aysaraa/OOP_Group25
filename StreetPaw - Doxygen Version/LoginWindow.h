#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <QGraphicsDropShadowEffect>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }
QT_END_NAMESPACE

/**
 * @brief Window for user authentication (Login and Register).
 *
 * Handles user user login, registration, and password recovery interactions.
 */
class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for LoginWindow.
     * @param parent The parent widget (optional).
     */
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    /**
     * @brief Clears input fields in the login and register forms.
     */
    void clearInputs();

signals:
    /**
     * @brief Signal emitted when a user successfully logs in.
     * @param userId The ID of the logged-in user.
     * @param userName The username of the logged-in user.
     * @param userRole The role of the logged-in user.
     */
    void loginSuccessful(int userId, const QString& userName, const QString& userRole);

private slots:
    /** @brief Slot handling login button click. */
    void onLoginClicked();
    /** @brief Slot handling register button click. */
    void onRegisterClicked();
    /** @brief Slot handling forgot password button click. */
    void onForgotPasswordClicked();
    /** @brief Slot to switch to the login view. */
    void switchToLogin();
    /** @brief Slot to switch to the register view. */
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
