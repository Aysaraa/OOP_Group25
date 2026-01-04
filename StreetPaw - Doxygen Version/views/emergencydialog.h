#ifndef EMERGENCYDIALOG_H
#define EMERGENCYDIALOG_H

#include "../models/emergencycase.h"
#include <QComboBox>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>

class EmergencyController;

/**
 * @brief Dialog for reporting or editing emergency cases.
 *
 * Provides a form for entering emergency details.
 */
class EmergencyDialog : public QDialog {
  Q_OBJECT

public:
  /**
   * @brief Constructs the EmergencyDialog.
   * @param controller The emergency controller.
   * @param emergency The emergency to edit (nullptr for new).
   * @param parent The parent widget.
   */
  explicit EmergencyDialog(EmergencyController *controller,
                           EmergencyCase *emergency = nullptr,
                           QWidget *parent = nullptr);
  ~EmergencyDialog() = default;

  /**
   * @brief Sets the current user's ID.
   * @param userId The user ID.
   */
  void setCurrentUserId(int userId) { m_currentUserId = userId; }

private slots:
  void onSaveClicked();
  void onCancelClicked();

private:
  void setupUI();
  void setupStyles();
  void loadEmergencyData();
  bool validateInput();
  void saveEmergency();

  EmergencyController *m_controller;

  QLineEdit *m_titleInput;
  QTextEdit *m_descriptionInput;
  QLineEdit *m_locationInput;
  QComboBox *m_severityCombo;
  QComboBox *m_statusCombo;
  QTextEdit *m_notesInput;

  QPushButton *m_saveBtn;
  QPushButton *m_cancelBtn;

  EmergencyCase *m_emergency;
  bool m_isEditMode;
  int m_currentUserId;
};

#endif // EMERGENCYDIALOG_H
