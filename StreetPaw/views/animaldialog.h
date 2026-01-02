#ifndef ANIMALDIALOG_H
#define ANIMALDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>

#include "animal.h"

class AnimalController;

class AnimalDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AnimalDialog(AnimalController* controller, Animal* animal = nullptr, QWidget *parent = nullptr);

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

    AnimalController* m_controller;
    Animal* m_animal;
    bool m_isEditMode;
    int m_currentUserId;
    QString m_photoPath;

    // Photo
    QLabel* m_photoLabel;
    QPushButton* m_selectPhotoBtn;
    QPushButton* m_removePhotoBtn;

    // Basic Info
    QLineEdit* m_nameInput;
    QComboBox* m_speciesCombo;
    QComboBox* m_genderCombo;
    QLineEdit* m_breedInput;
    QLineEdit* m_ageInput;
    QLineEdit* m_colorInput;

    // Location & Status
    QLineEdit* m_locationInput;
    QComboBox* m_statusCombo;
    QTextEdit* m_descriptionInput;

    // Options
    QCheckBox* m_neuteredCheck;
    QCheckBox* m_vaccinatedCheck;
    QCheckBox* m_adoptableCheck;

    // Buttons
    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;
};

#endif // ANIMALDIALOG_H
