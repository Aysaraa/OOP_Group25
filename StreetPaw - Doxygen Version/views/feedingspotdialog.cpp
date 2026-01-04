/**
 * @file feedingspotdialog.cpp
 * @brief Implementation of the FeedingSpotDialog class.
 *
 * This file contains the implementation of the FeedingSpotDialog, which
 * provides a dialog interface for adding and editing feeding spots.
 */

#include "feedingspotdialog.h"
#include "../controllers/feedingcontroller.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>

FeedingSpotDialog::FeedingSpotDialog(FeedingController *controller,
                                     FeedingSpot *spot, QWidget *parent)
    : QDialog(parent), m_controller(controller), m_spot(spot),
      m_isEditMode(spot != nullptr), m_currentUserId(-1) {
  setupUI();
  setupStyles();

  if (m_isEditMode) {
    setWindowTitle("Edit Feeding Spot");
    loadSpotData();
  } else {
    setWindowTitle("Add Feeding Spot");
  }
}

void FeedingSpotDialog::setupUI() {
  setMinimumSize(450, 400);
  setModal(true);

  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  mainLayout->setSpacing(20);
  mainLayout->setContentsMargins(30, 25, 30, 25);

  // Title
  QLabel *titleLabel = new QLabel(m_isEditMode ? "✏️ Edit Feeding Spot"
                                               : "➕ Add Feeding Spot");
  titleLabel->setStyleSheet(
      "font-size: 22px; font-weight: bold; color: #2d3748;");
  mainLayout->addWidget(titleLabel);

  // Form
  QFormLayout *formLayout = new QFormLayout();
  formLayout->setSpacing(15);

  m_nameInput = new QLineEdit();
  m_nameInput->setPlaceholderText("Enter spot name");
  formLayout->addRow("Name *:", m_nameInput);

  m_locationInput = new QLineEdit();
  m_locationInput->setPlaceholderText("Enter location/address");
  formLayout->addRow("Location *:", m_locationInput);

  m_capacitySpin = new QSpinBox();
  m_capacitySpin->setRange(1, 100);
  m_capacitySpin->setValue(10);
  m_capacitySpin->setSuffix(" animals");
  formLayout->addRow("Capacity:", m_capacitySpin);

  m_descriptionInput = new QTextEdit();
  m_descriptionInput->setPlaceholderText("Additional notes...");
  m_descriptionInput->setMaximumHeight(80);
  formLayout->addRow("Description:", m_descriptionInput);

  m_activeCheck = new QCheckBox("Active (visible to caretakers)");
  m_activeCheck->setChecked(true);
  formLayout->addRow("", m_activeCheck);

  mainLayout->addLayout(formLayout);

  // Buttons
  QHBoxLayout *buttonLayout = new QHBoxLayout();
  buttonLayout->setSpacing(15);

  m_cancelBtn = new QPushButton("Cancel");
  m_saveBtn = new QPushButton(m_isEditMode ? "💾 Save Changes" : "➕ Add Spot");

  m_cancelBtn->setMinimumHeight(45);
  m_saveBtn->setMinimumHeight(45);
  m_saveBtn->setMinimumWidth(150);

  buttonLayout->addStretch();
  buttonLayout->addWidget(m_cancelBtn);
  buttonLayout->addWidget(m_saveBtn);

  mainLayout->addStretch();
  mainLayout->addLayout(buttonLayout);

  connect(m_saveBtn, &QPushButton::clicked, this,
          &FeedingSpotDialog::onSaveClicked);
  connect(m_cancelBtn, &QPushButton::clicked, this,
          &FeedingSpotDialog::onCancelClicked);
}

void FeedingSpotDialog::setupStyles() {
  QString style = R"(
        QDialog {
            background-color: #f7fafc;
        }

        QLineEdit, QSpinBox {
            padding: 10px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 14px;
            background-color: #f7fafc;
            color: #2d3748;
        }
        QLineEdit:focus, QSpinBox:focus {
            border-color: #667eea;
            background-color: white;
        }

        QTextEdit {
            padding: 10px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 14px;
            background-color: #f7fafc;
            color: #2d3748;
        }
        QTextEdit:focus {
            border-color: #667eea;
            background-color: white;
        }

        QCheckBox {
            font-size: 14px;
            color: #4a5568;
        }

        QPushButton#saveBtn {
            background-color: #667eea;
            color: white;
            font-weight: bold;
            font-size: 15px;
            border: none;
            border-radius: 10px;
        }
        QPushButton#saveBtn:hover {
            background-color: #5a67d8;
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

void FeedingSpotDialog::loadSpotData() {
  if (!m_spot)
    return;

  m_nameInput->setText(m_spot->getName());
  m_locationInput->setText(m_spot->getLocation());
  m_capacitySpin->setValue(m_spot->getCapacity());
  m_descriptionInput->setText(m_spot->getDescription());
  m_activeCheck->setChecked(m_spot->isActive());
}

bool FeedingSpotDialog::validateInput() {
  if (m_nameInput->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please enter a name for the feeding spot.");
    m_nameInput->setFocus();
    return false;
  }

  if (m_locationInput->text().trimmed().isEmpty()) {
    QMessageBox::warning(this, "Validation Error",
                         "Please enter the location.");
    m_locationInput->setFocus();
    return false;
  }

  return true;
}

void FeedingSpotDialog::saveSpot() {
  if (!m_controller) {
    QMessageBox::critical(this, "Error", "No controller available.");
    return;
  }

  FeedingSpot spot;

  if (m_isEditMode && m_spot) {
    spot = *m_spot;
  }

  spot.setName(m_nameInput->text().trimmed());
  spot.setLocation(m_locationInput->text().trimmed());
  spot.setCapacity(m_capacitySpin->value());
  spot.setDescription(m_descriptionInput->toPlainText().trimmed());
  spot.setActive(m_activeCheck->isChecked());

  if (!m_isEditMode) {
    spot.setCaretakerId(m_currentUserId);
  }

  bool success = false;
  if (m_isEditMode) {
    success = m_controller->updateFeedingSpot(spot);
  } else {
    int id = m_controller->addFeedingSpot(spot);
    success = (id > 0);
  }

  if (success) {
    accept();
  } else {
    QMessageBox::critical(this, "Error", "Failed to save feeding spot.");
  }
}

void FeedingSpotDialog::onSaveClicked() {
  if (validateInput()) {
    saveSpot();
  }
}

void FeedingSpotDialog::onCancelClicked() { reject(); }
