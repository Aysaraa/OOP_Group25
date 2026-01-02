#ifndef FEEDINGSPOTDIALOG_H
#define FEEDINGSPOTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include "feedingspot.h"

class FeedingController;

class FeedingSpotDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FeedingSpotDialog(FeedingController* controller,
                               FeedingSpot* spot = nullptr,
                               QWidget *parent = nullptr);
    ~FeedingSpotDialog() = default;

    void setCurrentUserId(int userId) { m_currentUserId = userId; }

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUI();
    void setupStyles();
    void loadSpotData();
    bool validateInput();
    void saveSpot();

    FeedingController* m_controller;

    QLineEdit* m_nameInput;
    QLineEdit* m_locationInput;
    QTextEdit* m_descriptionInput;
    QSpinBox* m_capacitySpin;
    QCheckBox* m_activeCheck;

    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;

    FeedingSpot* m_spot;
    bool m_isEditMode;
    int m_currentUserId;
};

#endif // FEEDINGSPOTDIALOG_H
