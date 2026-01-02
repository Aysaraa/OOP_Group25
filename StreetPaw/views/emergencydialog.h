#ifndef EMERGENCYDIALOG_H
#define EMERGENCYDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>
#include "emergencycase.h"

class EmergencyController;

class EmergencyDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EmergencyDialog(EmergencyController* controller,
                             EmergencyCase* emergency = nullptr,
                             QWidget *parent = nullptr);
    ~EmergencyDialog() = default;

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

    EmergencyController* m_controller;

    QLineEdit* m_titleInput;
    QTextEdit* m_descriptionInput;
    QLineEdit* m_locationInput;
    QComboBox* m_severityCombo;
    QComboBox* m_statusCombo;
    QTextEdit* m_notesInput;

    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;

    EmergencyCase* m_emergency;
    bool m_isEditMode;
    int m_currentUserId;
};

#endif // EMERGENCYDIALOG_H
