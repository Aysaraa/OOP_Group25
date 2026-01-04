#ifndef FEEDINGSPOTDIALOG_H
#define FEEDINGSPOTDIALOG_H

#include "../models/feedingspot.h"
#include <QCheckBox>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTextEdit>

class FeedingController;

/**
 * @brief Dialog for managing feeding spots.
 *
 * Allows users to add or edit feeding spot details.
 */
class FeedingSpotDialog : public QDialog {
  Q_OBJECT

public:
  /**
   * @brief Constructs the FeedingSpotDialog.
   * @param controller The feeding controller.
   * @param spot The spot to edit (nullptr for new).
   * @param parent The parent widget.
   */
  explicit FeedingSpotDialog(FeedingController *controller,
                             FeedingSpot *spot = nullptr,
                             QWidget *parent = nullptr);
  ~FeedingSpotDialog() = default;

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
  void loadSpotData();
  bool validateInput();
  void saveSpot();

  FeedingController *m_controller;

  QLineEdit *m_nameInput;
  QLineEdit *m_locationInput;
  QTextEdit *m_descriptionInput;
  QSpinBox *m_capacitySpin;
  QCheckBox *m_activeCheck;

  QPushButton *m_saveBtn;
  QPushButton *m_cancelBtn;

  FeedingSpot *m_spot;
  bool m_isEditMode;
  int m_currentUserId;
};

#endif // FEEDINGSPOTDIALOG_H
