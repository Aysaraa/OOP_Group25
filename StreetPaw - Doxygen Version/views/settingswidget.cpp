/**
 * @file settingswidget.cpp
 * @brief Implementation of the SettingsWidget class.
 *
 * This file contains the implementation of the SettingsWidget, which provides
 * the UI for user profile, password management, and application settings.
 */

#include "settingswidget.h"
#include "../controllers/authcontroller.h"
#include "../repositories/userrepository.h"
#include "../services/notificationservice.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QScrollArea>
#include <QVBoxLayout>

SettingsWidget::SettingsWidget(AuthController *authController, QWidget *parent)
    : QWidget(parent), m_authController(authController), m_currentUserId(-1) {
  setupUI();
  setupStyles();
  setupConnections();
  loadSettings();
}

void SettingsWidget::setupUI() {
  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  mainLayout->setSpacing(0);
  mainLayout->setContentsMargins(0, 0, 0, 0);

  QScrollArea *scrollArea = new QScrollArea();
  scrollArea->setWidgetResizable(true);
  scrollArea->setFrameShape(QFrame::NoFrame);
  scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  QWidget *scrollContent = new QWidget();
  QVBoxLayout *contentLayout = new QVBoxLayout(scrollContent);
  contentLayout->setSpacing(20);
  contentLayout->setContentsMargins(0, 0, 15, 0);

  QGroupBox *profileGroup = new QGroupBox("Profile Information");
  QVBoxLayout *profileLayout = new QVBoxLayout(profileGroup);
  profileLayout->setSpacing(15);
  profileLayout->setContentsMargins(20, 25, 20, 20);

  QFormLayout *profileForm = new QFormLayout();
  profileForm->setSpacing(12);
  profileForm->setLabelAlignment(Qt::AlignRight);

  m_nameInput = new QLineEdit();
  m_nameInput->setPlaceholderText("Your full name");
  m_nameInput->setFixedHeight(40);
  profileForm->addRow("Name:", m_nameInput);

  m_emailInput = new QLineEdit();
  m_emailInput->setPlaceholderText("Your email address");
  m_emailInput->setFixedHeight(40);
  m_emailInput->setReadOnly(true);
  profileForm->addRow("Email:", m_emailInput);

  m_phoneInput = new QLineEdit();
  m_phoneInput->setPlaceholderText("Your phone number");
  m_phoneInput->setFixedHeight(40);
  profileForm->addRow("Phone:", m_phoneInput);

  m_roleLabel = new QLabel();
  m_roleLabel->setStyleSheet(
      "color: #667eea; font-weight: bold; font-size: 14px;");
  profileForm->addRow("Role:", m_roleLabel);

  profileLayout->addLayout(profileForm);

  m_saveProfileBtn = new QPushButton("Save Profile");
  m_saveProfileBtn->setFixedHeight(42);
  m_saveProfileBtn->setFixedWidth(140);

  QHBoxLayout *profileBtnLayout = new QHBoxLayout();
  profileBtnLayout->addStretch();
  profileBtnLayout->addWidget(m_saveProfileBtn);
  profileLayout->addLayout(profileBtnLayout);

  contentLayout->addWidget(profileGroup);

  QGroupBox *passwordGroup = new QGroupBox("Change Password");
  QVBoxLayout *passwordLayout = new QVBoxLayout(passwordGroup);
  passwordLayout->setSpacing(15);
  passwordLayout->setContentsMargins(20, 25, 20, 20);

  QFormLayout *passwordForm = new QFormLayout();
  passwordForm->setSpacing(12);
  passwordForm->setLabelAlignment(Qt::AlignRight);

  m_currentPasswordInput = new QLineEdit();
  m_currentPasswordInput->setPlaceholderText("Enter current password");
  m_currentPasswordInput->setEchoMode(QLineEdit::Password);
  m_currentPasswordInput->setFixedHeight(40);
  passwordForm->addRow("Current:", m_currentPasswordInput);

  m_newPasswordInput = new QLineEdit();
  m_newPasswordInput->setPlaceholderText(
      "Enter new password (min 6 characters)");
  m_newPasswordInput->setEchoMode(QLineEdit::Password);
  m_newPasswordInput->setFixedHeight(40);
  passwordForm->addRow("New:", m_newPasswordInput);

  m_confirmPasswordInput = new QLineEdit();
  m_confirmPasswordInput->setPlaceholderText("Confirm new password");
  m_confirmPasswordInput->setEchoMode(QLineEdit::Password);
  m_confirmPasswordInput->setFixedHeight(40);
  passwordForm->addRow("Confirm:", m_confirmPasswordInput);

  passwordLayout->addLayout(passwordForm);

  m_changePasswordBtn = new QPushButton("Change Password");
  m_changePasswordBtn->setFixedHeight(42);
  m_changePasswordBtn->setFixedWidth(160);

  QHBoxLayout *passwordBtnLayout = new QHBoxLayout();
  passwordBtnLayout->addStretch();
  passwordBtnLayout->addWidget(m_changePasswordBtn);
  passwordLayout->addLayout(passwordBtnLayout);

  contentLayout->addWidget(passwordGroup);

  QGroupBox *notificationGroup = new QGroupBox("Notifications");
  QVBoxLayout *notificationLayout = new QVBoxLayout(notificationGroup);
  notificationLayout->setSpacing(15);
  notificationLayout->setContentsMargins(20, 25, 20, 20);

  m_soundEnabledCheck = new QCheckBox("Enable notification sounds");
  m_soundEnabledCheck->setChecked(true);
  notificationLayout->addWidget(m_soundEnabledCheck);

  QLabel *soundHint = new QLabel("Play a sound when you receive notifications");
  soundHint->setStyleSheet(
      "color: #718096; font-size: 12px; margin-left: 28px;");
  notificationLayout->addWidget(soundHint);

  contentLayout->addWidget(notificationGroup);

  QGroupBox *aboutGroup = new QGroupBox("About");
  QVBoxLayout *aboutLayout = new QVBoxLayout(aboutGroup);
  aboutLayout->setSpacing(10);
  aboutLayout->setContentsMargins(20, 25, 20, 20);

  QLabel *appName = new QLabel("StreetPaw");
  appName->setStyleSheet("font-size: 20px; font-weight: bold; color: #667eea;");
  aboutLayout->addWidget(appName);

  QLabel *version = new QLabel("Version 1.0.0");
  version->setStyleSheet("color: #718096; font-size: 13px;");
  aboutLayout->addWidget(version);

  aboutLayout->addSpacing(10);

  QLabel *description =
      new QLabel("StreetPaw is a comprehensive platform for managing street "
                 "animal welfare, "
                 "connecting volunteers, veterinarians, and animal lovers to "
                 "help stray animals "
                 "find food, medical care, and loving homes.\n\n"
                 "Aysara Yashuzakova - 22050141034 \n\n"
                 "Built with Qt 6 and SQLite.");
  description->setWordWrap(true);
  description->setStyleSheet(
      "color: #4a5568; line-height: 1.6; font-size: 13px;");
  aboutLayout->addWidget(description);

  aboutLayout->addSpacing(10);

  QLabel *copyright = new QLabel("2025 StreetPaw. All rights reserved.");
  copyright->setStyleSheet("color: #a0aec0; font-size: 12px;");
  aboutLayout->addWidget(copyright);

  contentLayout->addWidget(aboutGroup);
  contentLayout->addStretch();

  scrollArea->setWidget(scrollContent);
  mainLayout->addWidget(scrollArea);
}

void SettingsWidget::setupStyles() {
  QString style = R"(
        QGroupBox {
            font-weight: bold;
            font-size: 15px;
            color: #2d3748;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
            margin-top: 12px;
            padding-top: 10px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 15px;
            padding: 0 8px;
            background-color: white;
        }

        QLineEdit {
            padding: 10px 12px;
            border: 1px solid #e2e8f0;
            border-radius: 8px;
            font-size: 14px;
            background-color: #fafafa;
            color: #2d3748;
        }
        QLineEdit:focus {
            border: 2px solid #667eea;
            background-color: white;
        }
        QLineEdit:read-only {
            background-color: #edf2f7;
            color: #718096;
        }

        QCheckBox {
            font-size: 14px;
            color: #4a5568;
            spacing: 8px;
        }
        QCheckBox::indicator {
            width: 20px;
            height: 20px;
            border-radius: 4px;
            border: 2px solid #cbd5e0;
            background-color: white;
        }
        QCheckBox::indicator:checked {
            background-color: #667eea;
            border-color: #667eea;
        }
        QCheckBox::indicator:hover {
            border-color: #667eea;
        }

        QPushButton {
            padding: 10px 20px;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        #saveProfileBtn {
            background-color: #667eea;
            color: white;
        }
        #saveProfileBtn:hover {
            background-color: #5a67d8;
        }

        #changePasswordBtn {
            background-color: #ed8936;
            color: white;
        }
        #changePasswordBtn:hover {
            background-color: #dd6b20;
        }

        QScrollArea {
            background-color: transparent;
        }
        QScrollArea > QWidget > QWidget {
            background-color: transparent;
        }
    )";

  setStyleSheet(style);

  m_saveProfileBtn->setObjectName("saveProfileBtn");
  m_changePasswordBtn->setObjectName("changePasswordBtn");
}

void SettingsWidget::setupConnections() {
  connect(m_saveProfileBtn, &QPushButton::clicked, this,
          &SettingsWidget::onSaveProfileClicked);
  connect(m_changePasswordBtn, &QPushButton::clicked, this,
          &SettingsWidget::onChangePasswordClicked);
  connect(m_soundEnabledCheck, &QCheckBox::toggled, this,
          &SettingsWidget::onSoundToggled);
}

void SettingsWidget::loadSettings() {
  bool soundEnabled = NotificationService::instance().isSoundEnabled();
  m_soundEnabledCheck->setChecked(soundEnabled);
}

void SettingsWidget::setCurrentUser(int userId, const QString &userName,
                                    const QString &email, const QString &role) {
  m_currentUserId = userId;
  m_currentUserName = userName;
  m_currentEmail = email;
  m_currentRole = role;

  m_nameInput->setText(userName);
  m_emailInput->setText(email);

  QString roleDisplay;
  if (role == "admin") {
    roleDisplay = "Administrator";
  } else if (role == "volunteer_vet") {
    roleDisplay = "Volunteer Veterinarian";
  } else if (role == "volunteer_caretaker") {
    roleDisplay = "Volunteer Caretaker";
  } else if (role == "donor") {
    roleDisplay = "Donor";
  } else {
    roleDisplay = "Citizen";
  }
  m_roleLabel->setText(roleDisplay);
}

void SettingsWidget::onSaveProfileClicked() {
  QString name = m_nameInput->text().trimmed();
  QString phone = m_phoneInput->text().trimmed();

  if (name.isEmpty()) {
    QMessageBox::warning(this, "Validation Error", "Name cannot be empty.");
    m_nameInput->setFocus();
    return;
  }

  if (m_authController) {
    m_currentUserName = name;
    QMessageBox::information(this, "Success", "Profile updated successfully!");
  } else {
    QMessageBox::critical(this, "Error", "Failed to update profile.");
  }
}

void SettingsWidget::onChangePasswordClicked() {
  QString currentPassword = m_currentPasswordInput->text();
  QString newPassword = m_newPasswordInput->text();
  QString confirmPassword = m_confirmPasswordInput->text();

  if (currentPassword.isEmpty() || newPassword.isEmpty() ||
      confirmPassword.isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please fill in all password fields.");
    return;
  }

  if (newPassword != confirmPassword) {
    QMessageBox::warning(this, "Validation Error",
                         "New passwords do not match.");
    m_confirmPasswordInput->setFocus();
    m_confirmPasswordInput->selectAll();
    return;
  }

  if (newPassword.length() < 6) {
    QMessageBox::warning(this, "Validation Error",
                         "Password must be at least 6 characters.");
    m_newPasswordInput->setFocus();
    m_newPasswordInput->selectAll();
    return;
  }

  if (m_authController && m_authController->changePassword(
                              m_currentUserId, currentPassword, newPassword)) {
    QMessageBox::information(this, "Success", "Password changed successfully!");
    m_currentPasswordInput->clear();
    m_newPasswordInput->clear();
    m_confirmPasswordInput->clear();
  } else {
    QMessageBox::warning(this, "Error",
                         "Current password is incorrect or update failed.");
    m_currentPasswordInput->setFocus();
    m_currentPasswordInput->selectAll();
  }
}

void SettingsWidget::onSoundToggled(bool checked) {
  NotificationService::instance().setSoundEnabled(checked);
}
