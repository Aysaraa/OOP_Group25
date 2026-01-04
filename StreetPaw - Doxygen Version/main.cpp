/**
 * @file main.cpp
 * @brief Entry point for the StreetPaw application.
 *
 * Initializes the Qt application, sets up the database connection,
 * applies styles, and launches the login window.
 */

#include "DatabaseManager.h"
#include "loginwindow.h"
#include "mainwindow.h"
#include <QApplication>
#include <QDebug>
#include <QMessageBox>
#include <QPalette>
#include <QStyleFactory>

/**
 * @brief Main entry point of the application.
 * @param argc Argument count.
 * @param argv Argument values.
 * @return Application execution status.
 */
int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  // STYLE PART:
  // This Part choice the text color with force mode.
  // Macos screen mode's change the text color. (Dark Mode -> White text)
  // This setup prevent the text color change for the screen mode
  app.setStyle(QStyleFactory::create("Fusion"));

  QPalette lightPalette;
  lightPalette.setColor(QPalette::Window, QColor(247, 250, 252));
  lightPalette.setColor(QPalette::WindowText, QColor(45, 55, 72));
  lightPalette.setColor(QPalette::Base, QColor(255, 255, 255));
  lightPalette.setColor(QPalette::AlternateBase, QColor(247, 250, 252));
  lightPalette.setColor(QPalette::ToolTipBase, QColor(255, 255, 255));
  lightPalette.setColor(QPalette::ToolTipText, QColor(45, 55, 72));
  lightPalette.setColor(QPalette::Text, QColor(45, 55, 72));
  lightPalette.setColor(QPalette::Button, QColor(255, 255, 255));
  lightPalette.setColor(QPalette::ButtonText, QColor(45, 55, 72));
  lightPalette.setColor(QPalette::BrightText, Qt::red);
  lightPalette.setColor(QPalette::Link, QColor(102, 126, 234));
  lightPalette.setColor(QPalette::Highlight, QColor(102, 126, 234));
  lightPalette.setColor(QPalette::HighlightedText, Qt::white);
  lightPalette.setColor(QPalette::Disabled, QPalette::Text,
                        QColor(160, 174, 192));
  lightPalette.setColor(QPalette::Disabled, QPalette::ButtonText,
                        QColor(160, 174, 192));

  app.setPalette(lightPalette);

  QCoreApplication::setApplicationName("StreetPaw");
  QCoreApplication::setApplicationVersion("1.0.0");
  QCoreApplication::setOrganizationName("StreetPaw");

  qInfo() << "========================================";
  qInfo() << "StreetPaw Application Starting...";
  qInfo() << "========================================";

  if (!DatabaseManager::instance().initialize()) {
    QMessageBox::critical(
        nullptr, "Error",
        "Failed to initialize database!\nApplication will close.");
    return -1;
  }

  qInfo() << "Database initialized successfully!";

  LoginWindow *loginWindow = new LoginWindow();
  MainWindow *mainWindow = new MainWindow();

  QObject::connect(
      loginWindow, &LoginWindow::loginSuccessful,
      [=](int userId, const QString &userName, const QString &userRole) {
        mainWindow->setCurrentUser(userId, userName, userRole);
        mainWindow->show();
        loginWindow->hide();
      });

  QObject::connect(mainWindow, &MainWindow::logoutRequested, [=]() {
    mainWindow->hide();
    loginWindow->clearInputs();
    loginWindow->show();
  });

  loginWindow->show();

  return app.exec();
}
