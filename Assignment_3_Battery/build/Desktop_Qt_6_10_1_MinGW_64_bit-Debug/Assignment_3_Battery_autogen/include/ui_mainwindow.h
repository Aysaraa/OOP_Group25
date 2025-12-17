/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "BatteryView.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayoutRoot;
    QGroupBox *groupControls;
    QVBoxLayout *verticalLayoutControls;
    QGroupBox *groupPack;
    QVBoxLayout *layoutPack;
    QRadioButton *radioSeries;
    QRadioButton *radioParallel;
    QPushButton *btnCreatePack;
    QGroupBox *groupBattery;
    QFormLayout *formBattery;
    QLabel *lblVoltage;
    QLineEdit *lineVoltage;
    QLabel *lblCapacity;
    QLineEdit *lineCapacity;
    QLabel *lblInitial;
    QLineEdit *lineInitialCharge;
    QLabel *lblHours;
    QLineEdit *lineHours;
    QPushButton *btnAddBattery;
    QHBoxLayout *layoutOps;
    QPushButton *btnUse;
    QPushButton *btnRecharge;
    QGroupBox *groupTotals;
    QFormLayout *formTotals;
    QLabel *lblTotalVoltage;
    QLabel *labelTotalVoltage;
    QLabel *lblTotalCapacity;
    QLabel *labelTotalCapacity;
    QLabel *lblTotalCharge;
    QLabel *labelTotalCharge;
    QSpacerItem *verticalSpacer;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *scrollContentLayout;
    BatteryView *batteryView;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayoutRoot = new QHBoxLayout(centralwidget);
        horizontalLayoutRoot->setObjectName("horizontalLayoutRoot");
        groupControls = new QGroupBox(centralwidget);
        groupControls->setObjectName("groupControls");
        verticalLayoutControls = new QVBoxLayout(groupControls);
        verticalLayoutControls->setObjectName("verticalLayoutControls");
        groupPack = new QGroupBox(groupControls);
        groupPack->setObjectName("groupPack");
        layoutPack = new QVBoxLayout(groupPack);
        layoutPack->setObjectName("layoutPack");
        radioSeries = new QRadioButton(groupPack);
        radioSeries->setObjectName("radioSeries");
        radioSeries->setChecked(true);

        layoutPack->addWidget(radioSeries);

        radioParallel = new QRadioButton(groupPack);
        radioParallel->setObjectName("radioParallel");

        layoutPack->addWidget(radioParallel);

        btnCreatePack = new QPushButton(groupPack);
        btnCreatePack->setObjectName("btnCreatePack");

        layoutPack->addWidget(btnCreatePack);


        verticalLayoutControls->addWidget(groupPack);

        groupBattery = new QGroupBox(groupControls);
        groupBattery->setObjectName("groupBattery");
        formBattery = new QFormLayout(groupBattery);
        formBattery->setObjectName("formBattery");
        lblVoltage = new QLabel(groupBattery);
        lblVoltage->setObjectName("lblVoltage");

        formBattery->setWidget(0, QFormLayout::ItemRole::LabelRole, lblVoltage);

        lineVoltage = new QLineEdit(groupBattery);
        lineVoltage->setObjectName("lineVoltage");

        formBattery->setWidget(0, QFormLayout::ItemRole::FieldRole, lineVoltage);

        lblCapacity = new QLabel(groupBattery);
        lblCapacity->setObjectName("lblCapacity");

        formBattery->setWidget(1, QFormLayout::ItemRole::LabelRole, lblCapacity);

        lineCapacity = new QLineEdit(groupBattery);
        lineCapacity->setObjectName("lineCapacity");

        formBattery->setWidget(1, QFormLayout::ItemRole::FieldRole, lineCapacity);

        lblInitial = new QLabel(groupBattery);
        lblInitial->setObjectName("lblInitial");

        formBattery->setWidget(2, QFormLayout::ItemRole::LabelRole, lblInitial);

        lineInitialCharge = new QLineEdit(groupBattery);
        lineInitialCharge->setObjectName("lineInitialCharge");

        formBattery->setWidget(2, QFormLayout::ItemRole::FieldRole, lineInitialCharge);

        lblHours = new QLabel(groupBattery);
        lblHours->setObjectName("lblHours");

        formBattery->setWidget(3, QFormLayout::ItemRole::LabelRole, lblHours);

        lineHours = new QLineEdit(groupBattery);
        lineHours->setObjectName("lineHours");

        formBattery->setWidget(3, QFormLayout::ItemRole::FieldRole, lineHours);

        btnAddBattery = new QPushButton(groupBattery);
        btnAddBattery->setObjectName("btnAddBattery");

        formBattery->setWidget(4, QFormLayout::ItemRole::LabelRole, btnAddBattery);

        layoutOps = new QHBoxLayout();
        layoutOps->setObjectName("layoutOps");
        btnUse = new QPushButton(groupBattery);
        btnUse->setObjectName("btnUse");

        layoutOps->addWidget(btnUse);

        btnRecharge = new QPushButton(groupBattery);
        btnRecharge->setObjectName("btnRecharge");

        layoutOps->addWidget(btnRecharge);


        formBattery->setLayout(4, QFormLayout::ItemRole::FieldRole, layoutOps);


        verticalLayoutControls->addWidget(groupBattery);

        groupTotals = new QGroupBox(groupControls);
        groupTotals->setObjectName("groupTotals");
        formTotals = new QFormLayout(groupTotals);
        formTotals->setObjectName("formTotals");
        lblTotalVoltage = new QLabel(groupTotals);
        lblTotalVoltage->setObjectName("lblTotalVoltage");

        formTotals->setWidget(0, QFormLayout::ItemRole::LabelRole, lblTotalVoltage);

        labelTotalVoltage = new QLabel(groupTotals);
        labelTotalVoltage->setObjectName("labelTotalVoltage");

        formTotals->setWidget(0, QFormLayout::ItemRole::FieldRole, labelTotalVoltage);

        lblTotalCapacity = new QLabel(groupTotals);
        lblTotalCapacity->setObjectName("lblTotalCapacity");

        formTotals->setWidget(1, QFormLayout::ItemRole::LabelRole, lblTotalCapacity);

        labelTotalCapacity = new QLabel(groupTotals);
        labelTotalCapacity->setObjectName("labelTotalCapacity");

        formTotals->setWidget(1, QFormLayout::ItemRole::FieldRole, labelTotalCapacity);

        lblTotalCharge = new QLabel(groupTotals);
        lblTotalCharge->setObjectName("lblTotalCharge");

        formTotals->setWidget(2, QFormLayout::ItemRole::LabelRole, lblTotalCharge);

        labelTotalCharge = new QLabel(groupTotals);
        labelTotalCharge->setObjectName("labelTotalCharge");

        formTotals->setWidget(2, QFormLayout::ItemRole::FieldRole, labelTotalCharge);


        verticalLayoutControls->addWidget(groupTotals);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayoutControls->addItem(verticalSpacer);


        horizontalLayoutRoot->addWidget(groupControls);

        scrollArea = new QScrollArea(centralwidget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::StyledPanel);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollContentLayout = new QVBoxLayout(scrollAreaWidgetContents);
        scrollContentLayout->setObjectName("scrollContentLayout");
        batteryView = new BatteryView(scrollAreaWidgetContents);
        batteryView->setObjectName("batteryView");
        batteryView->setMinimumSize(QSize(520, 360));

        scrollContentLayout->addWidget(batteryView);

        scrollArea->setWidget(scrollAreaWidgetContents);

        horizontalLayoutRoot->addWidget(scrollArea);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 900, 24));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Battery System", nullptr));
        groupControls->setTitle(QCoreApplication::translate("MainWindow", "Controls", nullptr));
        groupPack->setTitle(QCoreApplication::translate("MainWindow", "BatteryPack", nullptr));
        radioSeries->setText(QCoreApplication::translate("MainWindow", "SERIES", nullptr));
        radioParallel->setText(QCoreApplication::translate("MainWindow", "PARALLEL", nullptr));
        btnCreatePack->setText(QCoreApplication::translate("MainWindow", "Create Pack", nullptr));
        groupBattery->setTitle(QCoreApplication::translate("MainWindow", "Create Battery", nullptr));
        lblVoltage->setText(QCoreApplication::translate("MainWindow", "Voltage (V)", nullptr));
        lblCapacity->setText(QCoreApplication::translate("MainWindow", "Capacity (mAh)", nullptr));
        lblInitial->setText(QCoreApplication::translate("MainWindow", "Initial Charge", nullptr));
        lblHours->setText(QCoreApplication::translate("MainWindow", "Hours", nullptr));
        btnAddBattery->setText(QCoreApplication::translate("MainWindow", "Add Battery", nullptr));
        btnUse->setText(QCoreApplication::translate("MainWindow", "Use", nullptr));
        btnRecharge->setText(QCoreApplication::translate("MainWindow", "Recharge", nullptr));
        groupTotals->setTitle(QCoreApplication::translate("MainWindow", "Totals", nullptr));
        lblTotalVoltage->setText(QCoreApplication::translate("MainWindow", "Total Voltage", nullptr));
        labelTotalVoltage->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblTotalCapacity->setText(QCoreApplication::translate("MainWindow", "Total Capacity", nullptr));
        labelTotalCapacity->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        lblTotalCharge->setText(QCoreApplication::translate("MainWindow", "Total Charge", nullptr));
        labelTotalCharge->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
