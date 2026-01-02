#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "DatabaseManager.h"
#include "notificationservice.h"

#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QRegularExpression>


LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
    , m_currentUserId(-1)
{
    ui->setupUi(this);
    setupUI();
    setupStyles();
    setupConnections();
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::setupUI()
{
    setWindowTitle("StreetPaw - Login");
    setFixedSize(1000, 650);

    ui->stackedWidget->setCurrentIndex(0);

    QGraphicsDropShadowEffect* shadow1 = new QGraphicsDropShadowEffect(this);
    shadow1->setBlurRadius(30);
    shadow1->setColor(QColor(0, 0, 0, 60));
    shadow1->setOffset(0, 10);
    ui->loginCard->setGraphicsEffect(shadow1);

    QGraphicsDropShadowEffect* shadow2 = new QGraphicsDropShadowEffect(this);
    shadow2->setBlurRadius(30);
    shadow2->setColor(QColor(0, 0, 0, 60));
    shadow2->setOffset(0, 10);
    ui->registerCard->setGraphicsEffect(shadow2);

    ui->roleComboBox->clear();
    ui->roleComboBox->addItem("Citizen", "citizen");
    ui->roleComboBox->addItem("Volunteer Caretaker", "volunteer_caretaker");
    ui->roleComboBox->addItem("Volunteer Veterinarian", "volunteer_vet");
    ui->roleComboBox->addItem("Donor", "donor");
}

void LoginWindow::setupStyles()
{
    QString mainStyle = R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #667eea, stop:1 #764ba2);
        }

        QWidget#loginCard, QWidget#registerCard {
            background-color: white;
            border-radius: 20px;
        }

        QWidget#leftPanel {
            background: transparent;
        }

        QWidget#rightPanel {
            background-color: #f7fafc;
            border-top-left-radius: 30px;
            border-bottom-left-radius: 30px;
        }

        QLabel#titleLabel, QLabel#registerTitleLabel {
            color: #2d3748;
            font-size: 28px;
            font-weight: bold;
        }

        QLabel#subtitleLabel, QLabel#registerSubtitleLabel {
            color: #718096;
            font-size: 14px;
        }

        QLineEdit {
            padding: 15px 20px;
            border: 2px solid #e2e8f0;
            border-radius: 12px;
            font-size: 14px;
            background-color: #f7fafc;
            color: #2d3748;
        }

        QLineEdit:focus {
            border-color: #667eea;
            background-color: white;
        }

        QLineEdit:hover {
            border-color: #a0aec0;
        }

        QPushButton#loginButton, QPushButton#registerButton {
            padding: 15px;
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #667eea, stop:1 #764ba2);
            color: white;
            border: none;
            border-radius: 12px;
            font-size: 16px;
            font-weight: bold;
        }

        QPushButton#loginButton:hover, QPushButton#registerButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #5a67d8, stop:1 #6b46c1);
        }

        QPushButton#loginButton:pressed, QPushButton#registerButton:pressed {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #4c51bf, stop:1 #553c9a);
        }

        QPushButton#switchToRegisterBtn, QPushButton#switchToLoginBtn {
            color: #667eea;
            background: transparent;
            border: none;
            font-size: 14px;
            font-weight: bold;
        }

        QPushButton#switchToRegisterBtn:hover, QPushButton#switchToLoginBtn:hover {
            color: #5a67d8;
        }

        QPushButton#forgotPasswordBtn {
            color: #a0aec0;
            background: transparent;
            border: none;
            font-size: 13px;
        }

        QPushButton#forgotPasswordBtn:hover {
            color: #667eea;
        }

        QComboBox {
            padding: 15px 20px;
            border: 2px solid #e2e8f0;
            border-radius: 12px;
            font-size: 14px;
            background-color: #f7fafc;
            color: #2d3748;
        }

        QComboBox:focus {
            border-color: #667eea;
        }

        QComboBox::drop-down {
            border: none;
            width: 30px;
        }

        QComboBox QAbstractItemView {
            background-color: white;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            selection-background-color: #667eea;
        }

        QLabel#logoLabel {
            color: white;
            font-size: 42px;
            font-weight: bold;
        }

        QLabel#logoSubLabel {
            color: rgba(255, 255, 255, 0.9);
            font-size: 16px;
        }

        QLabel#noAccountLabel, QLabel#hasAccountLabel {
            color: #718096;
            font-size: 14px;
        }
    )";

    setStyleSheet(mainStyle);
}

void LoginWindow::setupConnections()
{
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui->registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(ui->switchToRegisterBtn, &QPushButton::clicked, this, &LoginWindow::switchToRegister);
    connect(ui->switchToLoginBtn, &QPushButton::clicked, this, &LoginWindow::switchToLogin);
    connect(ui->forgotPasswordBtn, &QPushButton::clicked, this, &LoginWindow::onForgotPasswordClicked);

    connect(ui->passwordInput, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
    connect(ui->confirmPasswordInput, &QLineEdit::returnPressed, this, &LoginWindow::onRegisterClicked);
}

void LoginWindow::onLoginClicked()
{
    if (!validateLoginInput()) {
        return;
    }

    QString email = ui->emailInput->text().trimmed();
    QString password = ui->passwordInput->text();

    if (authenticateUser(email, password)) {
        // Play login success sound
        NotificationService::instance().playNotificationSound();

        showSuccess("Login successful! Welcome, " + m_currentUserName);
        emit loginSuccessful(m_currentUserId, m_currentUserName, m_currentUserRole);
    } else {
        showError("Invalid email or password!");
    }
}

void LoginWindow::onRegisterClicked()
{
    if (!validateRegisterInput()) {
        return;
    }

    QString name = ui->nameInput->text().trimmed();
    QString email = ui->regEmailInput->text().trimmed();
    QString password = ui->regPasswordInput->text();
    QString role = ui->roleComboBox->currentData().toString();

    if (registerUser(name, email, password, role)) {
        // Play registration success sound
        NotificationService::instance().playNotificationSound(3);

        showSuccess("Registration successful! You can now log in.");
        switchToLogin();
        ui->emailInput->setText(email);
    } else {
        showError("Registration failed! This email may already be in use.");
    }
}

void LoginWindow::onForgotPasswordClicked()
{
    QMessageBox::information(this, "Forgot Password",
                             "Password reset feature coming soon.\n\n"
                             "Please contact admin:\nadmin@streetpaw.com");
}

void LoginWindow::switchToLogin()
{
    ui->stackedWidget->setCurrentIndex(0);
    clearInputs();
}

void LoginWindow::switchToRegister()
{
    ui->stackedWidget->setCurrentIndex(1);
    clearInputs();
}

bool LoginWindow::validateLoginInput()
{
    QString email = ui->emailInput->text().trimmed();
    QString password = ui->passwordInput->text();

    if (email.isEmpty()) {
        showError("Please enter your email address.");
        ui->emailInput->setFocus();
        return false;
    }

    QRegularExpression emailRegex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (!emailRegex.match(email).hasMatch()) {
        showError("Please enter a valid email address.");
        ui->emailInput->setFocus();
        return false;
    }

    if (password.isEmpty()) {
        showError("Please enter your password.");
        ui->passwordInput->setFocus();
        return false;
    }

    return true;
}

bool LoginWindow::validateRegisterInput()
{
    QString name = ui->nameInput->text().trimmed();
    QString email = ui->regEmailInput->text().trimmed();
    QString password = ui->regPasswordInput->text();
    QString confirmPassword = ui->confirmPasswordInput->text();

    if (name.isEmpty()) {
        showError("Please enter your name.");
        ui->nameInput->setFocus();
        return false;
    }

    if (name.length() < 2) {
        showError("Name must be at least 2 characters.");
        ui->nameInput->setFocus();
        return false;
    }

    if (email.isEmpty()) {
        showError("Please enter your email address.");
        ui->regEmailInput->setFocus();
        return false;
    }

    QRegularExpression emailRegex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (!emailRegex.match(email).hasMatch()) {
        showError("Please enter a valid email address.");
        ui->regEmailInput->setFocus();
        return false;
    }

    if (password.isEmpty()) {
        showError("Please create a password.");
        ui->regPasswordInput->setFocus();
        return false;
    }

    if (password.length() < 6) {
        showError("Password must be at least 6 characters.");
        ui->regPasswordInput->setFocus();
        return false;
    }

    if (password != confirmPassword) {
        showError("Passwords do not match!");
        ui->confirmPasswordInput->setFocus();
        return false;
    }

    return true;
}

bool LoginWindow::authenticateUser(const QString& email, const QString& password)
{
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare("SELECT id, name, role FROM users WHERE email = :email AND password = :password AND is_active = 1");
    query.bindValue(":email", email);
    query.bindValue(":password", password);

    if (query.exec() && query.next()) {
        m_currentUserId = query.value(0).toInt();
        m_currentUserName = query.value(1).toString();
        m_currentUserRole = query.value(2).toString();

        qInfo() << "User logged in:" << m_currentUserName << "(" << m_currentUserRole << ")";
        return true;
    }

    return false;
}

bool LoginWindow::registerUser(const QString& name, const QString& email,
                               const QString& password, const QString& role)
{
    QSqlQuery checkQuery(DatabaseManager::instance().database());
    checkQuery.prepare("SELECT id FROM users WHERE email = :email");
    checkQuery.bindValue(":email", email);

    if (checkQuery.exec() && checkQuery.next()) {
        return false;
    }

    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(R"(
        INSERT INTO users (name, email, password, role, is_verified, is_active)
        VALUES (:name, :email, :password, :role, :verified, 1)
    )");
    query.bindValue(":name", name);
    query.bindValue(":email", email);
    query.bindValue(":password", password);
    query.bindValue(":role", role);
    query.bindValue(":verified", (role == "citizen" || role == "donor") ? 1 : 0);

    if (query.exec()) {
        qInfo() << "New user registered:" << name << "(" << role << ")";
        return true;
    }

    qWarning() << "Failed to register user:" << query.lastError().text();
    return false;
}

void LoginWindow::showError(const QString& message)
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Error");
    msgBox.setText(message);
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setStyleSheet(R"(
        QMessageBox { background-color: white; }
        QMessageBox QLabel { color: #2d3748; font-size: 14px; }
        QPushButton {
            background-color: #667eea; color: white; border: none;
            padding: 8px 20px; border-radius: 6px; font-size: 14px;
        }
        QPushButton:hover { background-color: #5a67d8; }
    )");
    msgBox.exec();
}

void LoginWindow::showSuccess(const QString& message)
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Success");
    msgBox.setText(message);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStyleSheet(R"(
        QMessageBox { background-color: white; }
        QMessageBox QLabel { color: #2d3748; font-size: 14px; }
        QPushButton {
            background-color: #48bb78; color: white; border: none;
            padding: 8px 20px; border-radius: 6px; font-size: 14px;
        }
        QPushButton:hover { background-color: #38a169; }
    )");
    msgBox.exec();
}

void LoginWindow::clearInputs()
{
    ui->emailInput->clear();
    ui->passwordInput->clear();
    ui->nameInput->clear();
    ui->regEmailInput->clear();
    ui->regPasswordInput->clear();
    ui->confirmPasswordInput->clear();
}
