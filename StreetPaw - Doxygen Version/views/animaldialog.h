#ifndef ANIMALDIALOG_H
#define ANIMALDIALOG_H

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>

#include "../models/animal.h"

class AnimalController;

/**
 * @brief Dialog for adding or editing animal records.
 *
 * Provides a form for entering animal details, including photo selection.
 */
class AnimalDialog : public QDialog {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AnimalDialog.
   * @param controller The animal controller.
   * @param animal The animal to edit (nullptr for new animal).
   * @param parent The parent widget.
   */
  explicit AnimalDialog(AnimalController *controller, Animal *animal = nullptr,
                        QWidget *parent = nullptr);

  /**
   * @brief Sets the current user's ID.
   * @param userId The user ID.
   */
  void setCurrentUserId(int userId) { m_currentUserId = userId; }
  QString getAnimalName() const { return m_nameInput->text().trimmed(); }

private slots:
  void onSaveClicked();
  void onCancelClicked();
  void onSelectPhotoClicked();

private:
  void setupUI();
  void setupStyles();
  void loadAnimalData();
  bool validateInput();
  void saveAnimal();

  AnimalController *m_controller;
  Animal *m_animal;
  bool m_isEditMode;
  int m_currentUserId;
  QString m_photoPath;

  // Photo
  QLabel *m_photoLabel;
  QPushButton *m_selectPhotoBtn;
  QPushButton *m_removePhotoBtn;

  // Basic Info
  QLineEdit *m_nameInput;
  QComboBox *m_speciesCombo;
  QComboBox *m_genderCombo;
  QLineEdit *m_breedInput;
  QLineEdit *m_ageInput;
  QLineEdit *m_colorInput;

  // Location & Status
  QLineEdit *m_locationInput;
  QComboBox *m_statusCombo;
  QTextEdit *m_descriptionInput;

  // Options
  QCheckBox *m_neuteredCheck;
  QCheckBox *m_vaccinatedCheck;
  QCheckBox *m_adoptableCheck;

  // Buttons
  QPushButton *m_saveBtn;
  QPushButton *m_cancelBtn;
};

#endif // ANIMALDIALOG_H
