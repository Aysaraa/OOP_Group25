/**
 * @file emergencydialog.cpp
 * @brief Implementation of the EmergencyDialog class.
 *
 * This file contains the implementation of the EmergencyDialog, which provides
 * a dialog interface for reporting and updating emergency cases.
 */

#include "emergencydialog.h"
#include "../controllers/emergencycontroller.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>

EmergencyDialog::EmergencyDialog(EmergencyController *controller,
                                 EmergencyCase *emergency, QWidget *parent)
    : QDialog(parent), m_controller(controller), m_emergency(emergency),
      m_isEditMode(emergency != nullptr), m_currentUserId(-1) {
  setupUI();
  setupStyles();

  if (m_isEditMode) {
    setWindowTitle("View/Edit Emergency Case");
    loadEmergencyData();
  } else {
    setWindowTitle("Report Emergency");
  }
}

void EmergencyDialog::setupUI() {
  setMinimumSize(550, 550);
  setModal(true);

  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  mainLayout->setSpacing(20);
  mainLayout->setContentsMargins(30, 25, 30, 25);

  // Title
  QLabel *titleLabel = new QLabel(m_isEditMode ? "🚨 Emergency Case Details"
                                               : "🚨 Report Emergency");
  titleLabel->setStyleSheet(
      "font-size: 22px; font-weight: bold; color: #c53030;");
  mainLayout->addWidget(titleLabel);

  // Form
  QGroupBox *formGroup = new QGroupBox("Emergency Information");
  QFormLayout *formLayout = new QFormLayout(formGroup);
  formLayout->setSpacing(12);

  m_titleInput = new QLineEdit();
  m_titleInput->setPlaceholderText("Brief description of emergency");
  formLayout->addRow("Title *:", m_titleInput);

  m_locationInput = new QLineEdit();
  m_locationInput->setPlaceholderText("Where is the emergency?");
  formLayout->addRow("Location *:", m_locationInput);

  m_severityCombo = new QComboBox();
  m_severityCombo->addItem("⚪ Low - Not urgent", "low");
  m_severityCombo->addItem("🟡 Medium - Needs attention", "medium");
  m_severityCombo->addItem("🟠 High - Urgent", "high");
  m_severityCombo->addItem("🔴 Critical - Life threatening", "critical");
  m_severityCombo->setCurrentIndex(1); // Default to Medium
  formLayout->addRow("Severity *:", m_severityCombo);

  m_descriptionInput = new QTextEdit();
  m_descriptionInput->setPlaceholderText("Describe the emergency in detail...\n"
                                         "- What happened?\n"
                                         "- Animal condition?\n"
                                         "- Any visible injuries?");
  m_descriptionInput->setMaximumHeight(120);
  formLayout->addRow("Description *:", m_descriptionInput);

  mainLayout->addWidget(formGroup);

  // Status (only for edit mode)
  if (m_isEditMode) {
    QGroupBox *statusGroup = new QGroupBox("Status Information");
    QFormLayout *statusLayout = new QFormLayout(statusGroup);

    m_statusCombo = new QComboBox();
    m_statusCombo->addItem("🔴 Open", "open");
    m_statusCombo->addItem("🟠 Assigned", "assigned");
    m_statusCombo->addItem("🔵 In Progress", "in_progress");
    m_statusCombo->addItem("🟢 Resolved", "resolved");
    m_statusCombo->addItem("⚫ Closed", "closed");
    statusLayout->addRow("Status:", m_statusCombo);

    m_notesInput = new QTextEdit();
    m_notesInput->setPlaceholderText("Resolution notes...");
    m_notesInput->setMaximumHeight(80);
    statusLayout->addRow("Notes:", m_notesInput);

    mainLayout->addWidget(statusGroup);
  } else {
    m_statusCombo = nullptr;
    m_notesInput = nullptr;
  }

  // Buttons
  QHBoxLayout *buttonLayout = new QHBoxLayout();
  buttonLayout->setSpacing(15);

  m_cancelBtn = new QPushButton("Cancel");
  m_saveBtn =
      new QPushButton(m_isEditMode ? "💾 Save Changes" : "🚨 Report Emergency");

  m_cancelBtn->setMinimumHeight(45);
  m_saveBtn->setMinimumHeight(45);
  m_saveBtn->setMinimumWidth(180);

  buttonLayout->addStretch();
  buttonLayout->addWidget(m_cancelBtn);
  buttonLayout->addWidget(m_saveBtn);

  mainLayout->addStretch();
  mainLayout->addLayout(buttonLayout);

  connect(m_saveBtn, &QPushButton::clicked, this,
          &EmergencyDialog::onSaveClicked);
  connect(m_cancelBtn, &QPushButton::clicked, this,
          &EmergencyDialog::onCancelClicked);
}

void EmergencyDialog::setupStyles() {
  QString style = R"(
        QDialog {
            background-color: #fff5f5;
        }

        QGroupBox {
            font-weight: bold;
            font-size: 14px;
            color: #742a2a;
            border: 2px solid #feb2b2;
            border-radius: 10px;
            margin-top: 15px;
            padding-top: 15px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 15px;
            padding: 0 8px;
            background-color: white;
        }

        QLineEdit {
            padding: 10px;
            border: 2px solid #fed7d7;
            border-radius: 8px;
            font-size: 14px;
            background-color: #fffafa;
            color: #2d3748;
        }
        QLineEdit:focus {
            border-color: #fc8181;
            background-color: white;
        }

        QTextEdit {
            padding: 10px;
            border: 2px solid #fed7d7;
            border-radius: 8px;
            font-size: 14px;
            background-color: #fffafa;
            color: #2d3748;
        }
        QTextEdit:focus {
            border-color: #fc8181;
            background-color: white;
        }

        QComboBox {
            padding: 10px;
            border: 2px solid #fed7d7;
            border-radius: 8px;
            font-size: 14px;
            background-color: #fffafa;
            color: #2d3748;
        }
        QComboBox:focus {
            border-color: #fc8181;
            background-color: white;
        }
        QComboBox::drop-down {
            border: none;
            width: 30px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid #718096;
            margin-right: 10px;
        }
        QComboBox QAbstractItemView {
            background-color: white;
            border: 1px solid #feb2b2;
            border-radius: 4px;
            padding: 4px;
            outline: none;
        }
        QComboBox QAbstractItemView::item {
            padding: 8px 12px;
            min-height: 28px;
            color: #2d3748;
            background-color: white;
            border-radius: 4px;
            margin: 2px 4px;
        }
        QComboBox QAbstractItemView::item:hover {
            background-color: #fed7d7;
            color: #742a2a;
        }
        QComboBox QAbstractItemView::item:selected {
            background-color: #e53e3e;
            color: white;
        }

        QPushButton#saveBtn {
            background-color: #e53e3e;
            color: white;
            font-weight: bold;
            font-size: 15px;
            border: none;
            border-radius: 10px;
        }
        QPushButton#saveBtn:hover {
            background-color: #c53030;
        }

        QPushButton#cancelBtn {
            background-color: #e2e8f0;
            color: #4a5568;
            font-weight: bold;
            font-size: 15px;
            border: none;
            border-radius: 10px;
        }
        QPushButton#cancelBtn:hover {
            background-color: #cbd5e0;
        }
    )";

  setStyleSheet(style);
  m_saveBtn->setObjectName("saveBtn");
  m_cancelBtn->setObjectName("cancelBtn");
}

void EmergencyDialog::loadEmergencyData() {
  if (!m_emergency)
    return;

  m_titleInput->setText(m_emergency->getTitle());
  m_locationInput->setText(m_emergency->getLocation());
  m_descriptionInput->setText(m_emergency->getDescription());

  int sevIndex = m_severityCombo->findData(
      EmergencyCase::severityToString(m_emergency->getSeverity()));
  if (sevIndex >= 0)
    m_severityCombo->setCurrentIndex(sevIndex);

  if (m_statusCombo) {
    int statusIndex = m_statusCombo->findData(
        EmergencyCase::statusToString(m_emergency->getStatus()));
    if (statusIndex >= 0)
      m_statusCombo->setCurrentIndex(statusIndex);
  }

  if (m_notesInput) {
    m_notesInput->setText(m_emergency->getResolutionNotes());
  }
}

bool EmergencyDialog::validateInput() {
  if (m_titleInput->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please enter a title for the emergency.");
    m_titleInput->setFocus();
    return false;
  }

  if (m_locationInput->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please enter the location of the emergency.");
    m_locationInput->setFocus();
    return false;
  }

  if (m_descriptionInput->toPlainText().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please describe the emergency.");
    m_descriptionInput->setFocus();
    return false;
  }

  return true;
}

void EmergencyDialog::saveEmergency() {
  if (!m_controller) {
    QMessageBox::critical(this, "Error", "No controller available.");
    return;
  }

  EmergencyCase ec;

  if (m_isEditMode && m_emergency) {
    ec = *m_emergency;
  }

  ec.setTitle(m_titleInput->text().trimmed());
  ec.setLocation(m_locationInput->text().trimmed());
  ec.setDescription(m_descriptionInput->toPlainText().trimmed());
  ec.setSeverity(EmergencyCase::severityFromString(
      m_severityCombo->currentData().toString()));

  if (m_isEditMode && m_statusCombo) {
    ec.setStatus(EmergencyCase::statusFromString(
        m_statusCombo->currentData().toString()));
  }

  if (m_isEditMode && m_notesInput) {
    ec.setResolutionNotes(m_notesInput->toPlainText().trimmed());
  }

  if (!m_isEditMode) {
    ec.setReporterId(m_currentUserId);
    ec.setStatus(EmergencyCase::Status::Open);
  }

  bool success = false;
  if (m_isEditMode) {
    success = m_controller->updateEmergency(ec);
  } else {
    int id = m_controller->createEmergency(ec);
    success = (id > 0);
  }

  if (success) {
    accept();
  } else {
    QMessageBox::critical(this, "Error", "Failed to save emergency case.");
  }
}

void EmergencyDialog::onSaveClicked() {
  if (validateInput()) {
    saveEmergency();
  }
}

void EmergencyDialog::onCancelClicked() { reject(); }
