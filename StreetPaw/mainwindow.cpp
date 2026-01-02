#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "animalcontroller.h"
#include "feedingcontroller.h"
#include "emergencycontroller.h"
#include "adoptioncontroller.h"
#include "authcontroller.h"
#include "dashboardcontroller.h"
#include "notificationcontroller.h"

#include "animalswidget.h"
#include "feedingwidget.h"
#include "emergencywidget.h"
#include "adoptionwidget.h"
#include "settingswidget.h"
#include "awarenesswidget.h"

#include "notification.h"
#include "notificationservice.h"


#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QDebug>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_animalController(nullptr)
    , m_feedingController(nullptr)
    , m_emergencyController(nullptr)
    , m_adoptionController(nullptr)
    , m_authController(nullptr)
    , m_dashboardController(nullptr)
    , m_notificationController(nullptr)
    , m_animalsWidget(nullptr)
    , m_feedingWidget(nullptr)
    , m_emergencyWidget(nullptr)
    , m_adoptionWidget(nullptr)
    , m_settingsWidget(nullptr)
    , m_awarenessWidget(nullptr)
    , m_notificationBtn(nullptr)
    , m_notificationBadge(nullptr)
    , m_notificationMenu(nullptr)
    , m_notificationList(nullptr)
    , m_userId(-1)
    , m_activeButton(nullptr)
    , m_totalAnimalsLabel(nullptr)
    , m_catsLabel(nullptr)
    , m_dogsLabel(nullptr)
    , m_adoptableLabel(nullptr)
    , m_feedingSpotsLabel(nullptr)
    , m_feedingsTodayLabel(nullptr)
    , m_openEmergenciesLabel(nullptr)
    , m_criticalLabel(nullptr)
{
    ui->setupUi(this);

    setupControllers();
    setupUI();
    setupStyles();
    setupConnections();
    setupPages();
    setupNotificationBell();
}

MainWindow::~MainWindow()
{
    delete m_animalController;
    delete m_feedingController;
    delete m_emergencyController;
    delete m_adoptionController;
    delete m_authController;
    delete m_dashboardController;
    delete m_notificationController;
    delete ui;
}

void MainWindow::setupControllers()
{
    m_animalController = new AnimalController(this);
    m_feedingController = new FeedingController(this);
    m_emergencyController = new EmergencyController(this);
    m_adoptionController = new AdoptionController(this);
    m_authController = new AuthController(this);
    m_dashboardController = new DashboardController(this);
    m_notificationController = new NotificationController(this);
}

void MainWindow::setupUI()
{
    setWindowTitle("StreetPaw - Dashboard");
    setMinimumSize(1200, 750);
    setActiveButton(ui->dashboardBtn);
}

void MainWindow::setupNotificationBell()
{

    QWidget* header = ui->header;


    QVBoxLayout* oldLayout = qobject_cast<QVBoxLayout*>(header->layout());


    QLabel* pageTitle = ui->pageTitle;
    QLabel* pageSubtitle = ui->pageSubtitle;


    if (oldLayout) {
        oldLayout->removeWidget(pageTitle);
        oldLayout->removeWidget(pageSubtitle);
        delete oldLayout;
    }


    QHBoxLayout* newHeaderLayout = new QHBoxLayout(header);
    newHeaderLayout->setContentsMargins(25, 15, 25, 15);
    newHeaderLayout->setSpacing(15);


    QVBoxLayout* titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(2);
    titleLayout->addWidget(pageTitle);
    titleLayout->addWidget(pageSubtitle);

    newHeaderLayout->addLayout(titleLayout);
    newHeaderLayout->addStretch();

    // Notification Button
    m_notificationBtn = new QPushButton("🔔");
    m_notificationBtn->setObjectName("notificationBtn");
    m_notificationBtn->setFixedSize(45, 45);
    m_notificationBtn->setCursor(Qt::PointingHandCursor);
    m_notificationBtn->setStyleSheet(R"(
        QPushButton#notificationBtn {
            background-color: #f7fafc;
            border: 1px solid #e2e8f0;
            font-size: 20px;
            border-radius: 22px;
        }
        QPushButton#notificationBtn:hover {
            background-color: #edf2f7;
            border-color: #667eea;
        }
    )");

    newHeaderLayout->addWidget(m_notificationBtn);

    // Badge (unread count)
    m_notificationBadge = new QLabel(m_notificationBtn);
    m_notificationBadge->setObjectName("notificationBadge");
    m_notificationBadge->setFixedSize(20, 20);
    m_notificationBadge->setAlignment(Qt::AlignCenter);
    m_notificationBadge->move(26, -2);
    m_notificationBadge->setStyleSheet(R"(
        QLabel#notificationBadge {
            background-color: #f56565;
            color: white;
            font-size: 11px;
            font-weight: bold;
            border-radius: 10px;
            border: 2px solid white;
        }
    )");
    m_notificationBadge->hide();

    // Notification Menu
    m_notificationMenu = new QMenu(this);
    m_notificationMenu->setObjectName("notificationMenu");
    m_notificationMenu->setFixedWidth(350);
    m_notificationMenu->setStyleSheet(R"(
        QMenu#notificationMenu {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 12px;
            padding: 8px;
        }
        QMenu#notificationMenu::separator {
            height: 1px;
            background-color: #e2e8f0;
            margin: 5px 10px;
        }
    )");

    // Menu Header
    QWidget* menuHeader = new QWidget();
    QHBoxLayout* menuHeaderLayout = new QHBoxLayout(menuHeader);
    menuHeaderLayout->setContentsMargins(12, 8, 12, 8);

    QLabel* menuTitle = new QLabel("🔔 Notifications");
    menuTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");

    QPushButton* markAllBtn = new QPushButton("Mark all read");
    markAllBtn->setObjectName("markAllReadBtn");
    markAllBtn->setCursor(Qt::PointingHandCursor);
    markAllBtn->setStyleSheet(R"(
        QPushButton#markAllReadBtn {
            background-color: transparent;
            border: none;
            color: #667eea;
            font-size: 12px;
            padding: 5px 10px;
        }
        QPushButton#markAllReadBtn:hover {
            color: #5a67d8;
        }
    )");

    menuHeaderLayout->addWidget(menuTitle);
    menuHeaderLayout->addStretch();
    menuHeaderLayout->addWidget(markAllBtn);

    QWidgetAction* headerAction = new QWidgetAction(m_notificationMenu);
    headerAction->setDefaultWidget(menuHeader);
    m_notificationMenu->addAction(headerAction);

    m_notificationMenu->addSeparator();

    // Notification List
    m_notificationList = new QListWidget();
    m_notificationList->setObjectName("notificationList");
    m_notificationList->setFixedSize(330, 280);
    m_notificationList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_notificationList->setStyleSheet(R"(
        QListWidget#notificationList {
            background-color: white;
            border: none;
            outline: none;
        }
        QListWidget#notificationList::item {
            padding: 12px 8px;
            border-bottom: 1px solid #f0f0f0;
        }
        QListWidget#notificationList::item:hover {
            background-color: #f7fafc;
        }
        QListWidget#notificationList::item:selected {
            background-color: #ebf4ff;
            color: #2d3748;
        }
    )");

    QWidgetAction* listAction = new QWidgetAction(m_notificationMenu);
    listAction->setDefaultWidget(m_notificationList);
    m_notificationMenu->addAction(listAction);

    // Connect signals
    connect(m_notificationBtn, &QPushButton::clicked, this, &MainWindow::onNotificationBellClicked);
    connect(markAllBtn, &QPushButton::clicked, this, &MainWindow::onMarkAllReadClicked);
    connect(m_notificationList, &QListWidget::itemClicked, this, &MainWindow::onNotificationItemClicked);

    // Connect to controller signals
    connect(m_notificationController, &NotificationController::notificationReceived,
            this, &MainWindow::onNotificationReceived);
    connect(m_notificationController, &NotificationController::unreadCountChanged,
            this, &MainWindow::onUnreadCountChanged);

    qDebug() << "[MainWindow] Notification bell setup complete";
}

void MainWindow::updateNotificationBadge(int count)
{
    if (count > 0) {
        m_notificationBadge->setText(count > 99 ? "99+" : QString::number(count));
        m_notificationBadge->show();
    } else {
        m_notificationBadge->hide();
    }
}

void MainWindow::refreshNotificationList()
{
    m_notificationList->clear();

    QList<Notification> notifications = m_notificationController->getNotifications(20);

    if (notifications.isEmpty()) {
        QListWidgetItem* emptyItem = new QListWidgetItem("No notifications yet");
        emptyItem->setTextAlignment(Qt::AlignCenter);
        emptyItem->setFlags(emptyItem->flags() & ~Qt::ItemIsSelectable);
        emptyItem->setForeground(QColor("#a0aec0"));
        m_notificationList->addItem(emptyItem);
        return;
    }

    for (const Notification& notif : notifications) {
        QListWidgetItem* item = new QListWidgetItem();

        // Icon based on type
        QString icon;
        switch (notif.getType()) {
        case Notification::Type::Emergency: icon = "🚨"; break;
        case Notification::Type::Warning: icon = "⚠️"; break;
        case Notification::Type::Success: icon = "✅"; break;
        case Notification::Type::Error: icon = "❌"; break;
        case Notification::Type::Reminder: icon = "⏰"; break;
        default: icon = "ℹ️"; break;
        }

        QString text = QString("%1 %2\n%3")
                           .arg(icon)
                           .arg(notif.getTitle())
                           .arg(notif.getMessage().left(50) + (notif.getMessage().length() > 50 ? "..." : ""));

        item->setText(text);
        item->setData(Qt::UserRole, notif.getId());

        // Style for unread
        if (!notif.isRead()) {
            QFont font = item->font();
            font.setBold(true);
            item->setFont(font);
            item->setBackground(QColor("#ebf8ff"));
        }

        m_notificationList->addItem(item);
    }
}

void MainWindow::onNotificationBellClicked()
{
    refreshNotificationList();

    // Show menu below the button
    QPoint pos = m_notificationBtn->mapToGlobal(QPoint(0, m_notificationBtn->height()));
    pos.setX(pos.x() - m_notificationMenu->width() + m_notificationBtn->width());
    m_notificationMenu->popup(pos);
}

void MainWindow::onNotificationItemClicked(QListWidgetItem* item)
{
    int notificationId = item->data(Qt::UserRole).toInt();
    if (notificationId > 0) {
        m_notificationController->markAsRead(notificationId);

        // Update item appearance
        QFont font = item->font();
        font.setBold(false);
        item->setFont(font);
        item->setBackground(Qt::white);
    }
}

void MainWindow::onMarkAllReadClicked()
{
    m_notificationController->markAllAsRead();
    refreshNotificationList();
    updateNotificationBadge(0);
    m_notificationMenu->close();
}

void MainWindow::onNotificationReceived(const Notification& notification)
{
    Q_UNUSED(notification);
    // Update badge count
    int count = m_notificationController->getUnreadCount();
    updateNotificationBadge(count);
}

void MainWindow::onUnreadCountChanged(int count)
{
    updateNotificationBadge(count);
}

void MainWindow::setupPages()
{
    // ===== Dashboard Page (Index 0) =====
    setupDashboard();

    // ===== Animals Page (Index 1) =====
    QWidget* animalsPage = ui->stackedWidget->widget(1);
    QLayout* animalsLayout = animalsPage->layout();
    if (animalsLayout) {
        QLayoutItem* item;
        while ((item = animalsLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete animalsLayout;
    }
    QVBoxLayout* animalsNewLayout = new QVBoxLayout(animalsPage);
    animalsNewLayout->setContentsMargins(0, 0, 0, 0);
    m_animalsWidget = new AnimalsWidget(m_animalController, animalsPage);
    animalsNewLayout->addWidget(m_animalsWidget);

    // ===== Feeding Page (Index 2) =====
    QWidget* feedingPage = ui->stackedWidget->widget(2);
    QLayout* feedingLayout = feedingPage->layout();
    if (feedingLayout) {
        QLayoutItem* item;
        while ((item = feedingLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete feedingLayout;
    }
    QVBoxLayout* feedingNewLayout = new QVBoxLayout(feedingPage);
    feedingNewLayout->setContentsMargins(0, 0, 0, 0);
    m_feedingWidget = new FeedingWidget(m_feedingController, feedingPage);
    feedingNewLayout->addWidget(m_feedingWidget);

    // ===== Emergency Page (Index 3) =====
    QWidget* emergencyPage = ui->stackedWidget->widget(3);
    QLayout* emergencyLayout = emergencyPage->layout();
    if (emergencyLayout) {
        QLayoutItem* item;
        while ((item = emergencyLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete emergencyLayout;
    }
    QVBoxLayout* emergencyNewLayout = new QVBoxLayout(emergencyPage);
    emergencyNewLayout->setContentsMargins(0, 0, 0, 0);
    m_emergencyWidget = new EmergencyWidget(m_emergencyController, emergencyPage);
    emergencyNewLayout->addWidget(m_emergencyWidget);

    // ===== Adoption Page (Index 4) =====
    QWidget* adoptionPage = ui->stackedWidget->widget(4);
    QLayout* adoptionLayout = adoptionPage->layout();
    if (adoptionLayout) {
        QLayoutItem* item;
        while ((item = adoptionLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete adoptionLayout;
    }
    QVBoxLayout* adoptionNewLayout = new QVBoxLayout(adoptionPage);
    adoptionNewLayout->setContentsMargins(0, 0, 0, 0);
    m_adoptionWidget = new AdoptionWidget(m_adoptionController, m_animalController, adoptionPage);
    adoptionNewLayout->addWidget(m_adoptionWidget);

    // ===== Awareness Page (Index 5) =====
    QWidget* awarenessPage = ui->stackedWidget->widget(5);
    QLayout* awarenessLayout = awarenessPage->layout();
    if (awarenessLayout) {
        QLayoutItem* item;
        while ((item = awarenessLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete awarenessLayout;
    }
    QVBoxLayout* awarenessNewLayout = new QVBoxLayout(awarenessPage);
    awarenessNewLayout->setContentsMargins(0, 0, 0, 0);
    m_awarenessWidget = new AwarenessWidget(awarenessPage);
    awarenessNewLayout->addWidget(m_awarenessWidget);

    // ===== Settings Page (Index 6) =====
    QWidget* settingsPage = ui->stackedWidget->widget(6);
    QLayout* settingsLayout = settingsPage->layout();
    if (settingsLayout) {
        QLayoutItem* item;
        while ((item = settingsLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete settingsLayout;
    }
    QVBoxLayout* settingsNewLayout = new QVBoxLayout(settingsPage);
    settingsNewLayout->setContentsMargins(0, 0, 0, 0);
    m_settingsWidget = new SettingsWidget(m_authController, settingsPage);
    settingsNewLayout->addWidget(m_settingsWidget);
}

void MainWindow::setupDashboard()
{
    QWidget* dashboardPage = ui->stackedWidget->widget(0);
    QLayout* existingLayout = dashboardPage->layout();
    if (existingLayout) {
        QLayoutItem* item;
        while ((item = existingLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete existingLayout;
    }

    QVBoxLayout* mainLayout = new QVBoxLayout(dashboardPage);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // Welcome message
    QLabel* welcomeLabel = new QLabel("Welcome back! Here's your dashboard overview.");
    welcomeLabel->setStyleSheet("font-size: 16px; color: #718096; margin-bottom: 10px;");
    mainLayout->addWidget(welcomeLabel);

    // Stats Grid
    QGridLayout* statsGrid = new QGridLayout();
    statsGrid->setSpacing(20);

    // Row 1 - Animal Stats
    QWidget* totalAnimalsCard = createStatCard("Total Animals", "0", "🐾", "#667eea");
    QWidget* catsCard = createStatCard("Cats", "0", "🐱", "#ed8936");
    QWidget* dogsCard = createStatCard("Dogs", "0", "🐕", "#48bb78");
    QWidget* adoptableCard = createStatCard("Adoptable", "0", "🏠", "#9f7aea");

    m_totalAnimalsLabel = totalAnimalsCard->findChild<QLabel*>("valueLabel");
    m_catsLabel = catsCard->findChild<QLabel*>("valueLabel");
    m_dogsLabel = dogsCard->findChild<QLabel*>("valueLabel");
    m_adoptableLabel = adoptableCard->findChild<QLabel*>("valueLabel");

    statsGrid->addWidget(totalAnimalsCard, 0, 0);
    statsGrid->addWidget(catsCard, 0, 1);
    statsGrid->addWidget(dogsCard, 0, 2);
    statsGrid->addWidget(adoptableCard, 0, 3);

    // Row 2 - Feeding & Emergency Stats
    QWidget* feedingSpotsCard = createStatCard("Feeding Spots", "0", "📍", "#38b2ac");
    QWidget* feedingsTodayCard = createStatCard("Feedings Today", "0", "🍽️", "#4299e1");
    QWidget* openEmergenciesCard = createStatCard("Open Emergencies", "0", "🚨", "#f56565");
    QWidget* criticalCard = createStatCard("Critical Cases", "0", "⚠️", "#c53030");

    m_feedingSpotsLabel = feedingSpotsCard->findChild<QLabel*>("valueLabel");
    m_feedingsTodayLabel = feedingsTodayCard->findChild<QLabel*>("valueLabel");
    m_openEmergenciesLabel = openEmergenciesCard->findChild<QLabel*>("valueLabel");
    m_criticalLabel = criticalCard->findChild<QLabel*>("valueLabel");

    statsGrid->addWidget(feedingSpotsCard, 1, 0);
    statsGrid->addWidget(feedingsTodayCard, 1, 1);
    statsGrid->addWidget(openEmergenciesCard, 1, 2);
    statsGrid->addWidget(criticalCard, 1, 3);

    mainLayout->addLayout(statsGrid);

    // Quick Actions Section
    QLabel* actionsTitle = new QLabel("Quick Actions");
    actionsTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748; margin-top: 20px;");
    mainLayout->addWidget(actionsTitle);

    QHBoxLayout* actionsLayout = new QHBoxLayout();
    actionsLayout->setSpacing(15);

    QPushButton* addAnimalBtn = new QPushButton("➕ Add Animal");
    QPushButton* reportEmergencyBtn = new QPushButton("🚨 Report Emergency");
    QPushButton* logFeedingBtn = new QPushButton("🍽️ Log Feeding");
    QPushButton* refreshBtn = new QPushButton("🔄 Refresh");

    QString btnStyle = R"(
        QPushButton {
            padding: 15px 25px;
            font-size: 14px;
            font-weight: bold;
            border: none;
            border-radius: 10px;
            color: white;
        }
    )";

    addAnimalBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #667eea; } QPushButton:hover { background-color: #5a67d8; }");
    reportEmergencyBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #f56565; } QPushButton:hover { background-color: #e53e3e; }");
    logFeedingBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #48bb78; } QPushButton:hover { background-color: #38a169; }");
    refreshBtn->setStyleSheet(btnStyle + "QPushButton { background-color: #4299e1; } QPushButton:hover { background-color: #3182ce; }");

    addAnimalBtn->setCursor(Qt::PointingHandCursor);
    reportEmergencyBtn->setCursor(Qt::PointingHandCursor);
    logFeedingBtn->setCursor(Qt::PointingHandCursor);
    refreshBtn->setCursor(Qt::PointingHandCursor);

    actionsLayout->addWidget(addAnimalBtn);
    actionsLayout->addWidget(reportEmergencyBtn);
    actionsLayout->addWidget(logFeedingBtn);
    actionsLayout->addWidget(refreshBtn);
    actionsLayout->addStretch();

    mainLayout->addLayout(actionsLayout);
    mainLayout->addStretch();

    // Connect quick action buttons
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::refreshDashboard);
    connect(addAnimalBtn, &QPushButton::clicked, this, &MainWindow::onAnimalsClicked);
    connect(reportEmergencyBtn, &QPushButton::clicked, this, &MainWindow::onEmergencyClicked);
    connect(logFeedingBtn, &QPushButton::clicked, this, &MainWindow::onFeedingClicked);
}

QWidget* MainWindow::createStatCard(const QString& title, const QString& value,
                                    const QString& icon, const QString& color)
{
    QFrame* card = new QFrame();
    card->setObjectName("statCard");
    card->setStyleSheet(QString(R"(
        QFrame#statCard {
            background-color: white;
            border-radius: 15px;
            border-left: 5px solid %1;
        }
    )").arg(color));
    card->setMinimumSize(200, 120);
    card->setMaximumHeight(140);

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 15, 20, 15);
    layout->setSpacing(8);

    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* iconLabel = new QLabel(icon);
    iconLabel->setStyleSheet("font-size: 24px;");
    QLabel* titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("font-size: 13px; color: #718096; font-weight: 500;");
    headerLayout->addWidget(iconLabel);
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();

    QLabel* valueLabel = new QLabel(value);
    valueLabel->setObjectName("valueLabel");
    valueLabel->setStyleSheet(QString("font-size: 32px; font-weight: bold; color: %1;").arg(color));

    layout->addLayout(headerLayout);
    layout->addWidget(valueLabel);
    layout->addStretch();

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 30));
    shadow->setOffset(0, 5);
    card->setGraphicsEffect(shadow);

    return card;
}

void MainWindow::updateDashboardStats()
{
    if (!m_dashboardController) return;

    DashboardStats stats = m_dashboardController->getStats();

    if (m_totalAnimalsLabel) m_totalAnimalsLabel->setText(QString::number(stats.totalAnimals));
    if (m_catsLabel) m_catsLabel->setText(QString::number(stats.catCount));
    if (m_dogsLabel) m_dogsLabel->setText(QString::number(stats.dogCount));
    if (m_adoptableLabel) m_adoptableLabel->setText(QString::number(stats.adoptableCount));
    if (m_feedingSpotsLabel) m_feedingSpotsLabel->setText(QString::number(stats.activeFeedingSpots));
    if (m_feedingsTodayLabel) m_feedingsTodayLabel->setText(QString::number(stats.feedingsToday));
    if (m_openEmergenciesLabel) m_openEmergenciesLabel->setText(QString::number(stats.openEmergencies));
    if (m_criticalLabel) m_criticalLabel->setText(QString::number(stats.criticalEmergencies));
}

void MainWindow::refreshDashboard()
{
    updateDashboardStats();

    // Also refresh notification count
    if (m_notificationController) {
        int count = m_notificationController->getUnreadCount();
        updateNotificationBadge(count);
    }

    qInfo() << "[MainWindow] Dashboard refreshed";
}

void MainWindow::setCurrentUser(int userId, const QString& userName, const QString& userRole)
{
    m_userId = userId;
    m_userName = userName;
    m_userRole = userRole;

    ui->userNameLabel->setText(userName);

    QString roleDisplay = (userRole == "admin") ? "Administrator" :
                              (userRole == "volunteer_vet") ? "Volunteer Veterinarian" :
                              (userRole == "volunteer_caretaker") ? "Volunteer Caretaker" :
                              (userRole == "donor") ? "Donor" : "Citizen";
    ui->userRoleLabel->setText(roleDisplay);

    // Update notification controller with current user
    if (m_notificationController) {
        m_notificationController->setCurrentUserId(userId);

        NotificationService::instance().createNotification(
            userId,
            "👋 Welcome to StreetPaw!",
            QString("Hello %1! Thank you for helping street animals.").arg(userName),
            Notification::Type::Success
            );
        int unreadCount = m_notificationController->getUnreadCount();
        updateNotificationBadge(unreadCount);
    }

    // Update widgets with user info
    if (m_animalsWidget) {
        m_animalsWidget->setCurrentUserId(userId);
    }
    if (m_feedingWidget) {
        m_feedingWidget->setCurrentUserId(userId);
    }
    if (m_emergencyWidget) {
        m_emergencyWidget->setCurrentUserId(userId);
        m_emergencyWidget->setCurrentUserRole(userRole);
    }
    if (m_adoptionWidget) {
        m_adoptionWidget->setCurrentUserId(userId);
        m_adoptionWidget->setCurrentUserRole(userRole);
    }
    if (m_settingsWidget) {
        m_settingsWidget->setCurrentUser(userId, userName, "", userRole);
    }

    updateSidebarForRole();
    onDashboardClicked();
}

void MainWindow::setupStyles()
{
    QString style = R"(
        QMainWindow {
            background-color: #f0f2f5;
        }
        QWidget#sidebar {
            background-color: #1a1a2e;
            border-top-right-radius: 20px;
            border-bottom-right-radius: 20px;
        }
        QLabel#appLogo {
            color: white;
            font-size: 24px;
            font-weight: bold;
            padding: 20px;
        }
        QLabel#userNameLabel {
            color: white;
            font-size: 16px;
            font-weight: bold;
        }
        QLabel#userRoleLabel {
            color: #a0aec0;
            font-size: 12px;
        }
        QPushButton#dashboardBtn, QPushButton#animalsBtn, QPushButton#feedingBtn,
        QPushButton#emergencyBtn, QPushButton#adoptionBtn, QPushButton#awarenessBtn,
        QPushButton#settingsBtn, QPushButton#logoutBtn {
            text-align: left;
            padding: 15px 20px;
            border: none;
            border-radius: 10px;
            color: #a0aec0;
            font-size: 14px;
            background-color: transparent;
            margin: 3px 10px;
        }
        QPushButton#dashboardBtn:hover, QPushButton#animalsBtn:hover, QPushButton#feedingBtn:hover,
        QPushButton#emergencyBtn:hover, QPushButton#adoptionBtn:hover, QPushButton#awarenessBtn:hover,
        QPushButton#settingsBtn:hover {
            background-color: #16213e;
            color: white;
        }
        QPushButton#dashboardBtn:checked, QPushButton#animalsBtn:checked, QPushButton#feedingBtn:checked,
        QPushButton#emergencyBtn:checked, QPushButton#adoptionBtn:checked, QPushButton#awarenessBtn:checked,
        QPushButton#settingsBtn:checked {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2);
            color: white;
        }
        QPushButton#logoutBtn {
            color: #fc8181;
        }
        QPushButton#logoutBtn:hover {
            background-color: rgba(252, 129, 129, 0.1);
            color: #fc8181;
        }
        QWidget#contentArea {
            background-color: #f0f2f5;
        }
        QWidget#header {
            background-color: white;
            border-radius: 15px;
        }
        QLabel#pageTitle {
            color: #2d3748;
            font-size: 24px;
            font-weight: bold;
        }
        QLabel#pageSubtitle {
            color: #718096;
            font-size: 14px;
        }
    )";
    setStyleSheet(style);
}

void MainWindow::setupConnections()
{
    connect(ui->dashboardBtn, &QPushButton::clicked, this, &MainWindow::onDashboardClicked);
    connect(ui->animalsBtn, &QPushButton::clicked, this, &MainWindow::onAnimalsClicked);
    connect(ui->feedingBtn, &QPushButton::clicked, this, &MainWindow::onFeedingClicked);
    connect(ui->emergencyBtn, &QPushButton::clicked, this, &MainWindow::onEmergencyClicked);
    connect(ui->adoptionBtn, &QPushButton::clicked, this, &MainWindow::onAdoptionClicked);
    connect(ui->awarenessBtn, &QPushButton::clicked, this, &MainWindow::onAwarenessClicked);
    connect(ui->settingsBtn, &QPushButton::clicked, this, &MainWindow::onSettingsClicked);
    connect(ui->logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
}

void MainWindow::updateSidebarForRole()
{
    // All buttons visible for everyone
    ui->dashboardBtn->setVisible(true);
    ui->animalsBtn->setVisible(true);
    ui->feedingBtn->setVisible(true);      // Everyone can see
    ui->emergencyBtn->setVisible(true);    // Everyone can see
    ui->adoptionBtn->setVisible(true);
    ui->awarenessBtn->setVisible(true);
    ui->settingsBtn->setVisible(true);
}

void MainWindow::setActiveButton(QPushButton* button)
{
    if (m_activeButton) {
        m_activeButton->setChecked(false);
    }
    m_activeButton = button;
    if (m_activeButton) {
        m_activeButton->setChecked(true);
    }
}

void MainWindow::onDashboardClicked()
{
    setActiveButton(ui->dashboardBtn);
    ui->stackedWidget->setCurrentIndex(0);
    ui->pageTitle->setText("Dashboard");
    ui->pageSubtitle->setText("Overview and statistics");
    refreshDashboard();
}

void MainWindow::onAnimalsClicked()
{
    setActiveButton(ui->animalsBtn);
    ui->stackedWidget->setCurrentIndex(1);
    ui->pageTitle->setText("Animals");
    ui->pageSubtitle->setText("View and manage registered animals");
    if (m_animalsWidget) m_animalsWidget->refreshData();
}

void MainWindow::onFeedingClicked()
{
    setActiveButton(ui->feedingBtn);
    ui->stackedWidget->setCurrentIndex(2);
    ui->pageTitle->setText("Feeding Spots");
    ui->pageSubtitle->setText("Manage feeding locations");
    if (m_feedingWidget) m_feedingWidget->refreshData();
}

void MainWindow::onEmergencyClicked()
{
    setActiveButton(ui->emergencyBtn);
    ui->stackedWidget->setCurrentIndex(3);
    ui->pageTitle->setText("Emergency Cases");
    ui->pageSubtitle->setText("View and manage emergency cases");
    if (m_emergencyWidget) m_emergencyWidget->refreshData();
}

void MainWindow::onAdoptionClicked()
{
    setActiveButton(ui->adoptionBtn);
    ui->stackedWidget->setCurrentIndex(4);
    ui->pageTitle->setText("Adoption");
    ui->pageSubtitle->setText("Find a loving home for animals");
    if (m_adoptionWidget) m_adoptionWidget->refreshData();
}

void MainWindow::onAwarenessClicked()
{
    setActiveButton(ui->awarenessBtn);
    ui->stackedWidget->setCurrentIndex(5);
    ui->pageTitle->setText("Awareness");
    ui->pageSubtitle->setText("Educational content and information");
}

void MainWindow::onSettingsClicked()
{
    setActiveButton(ui->settingsBtn);
    ui->stackedWidget->setCurrentIndex(6);
    ui->pageTitle->setText("Settings");
    ui->pageSubtitle->setText("Manage your account and preferences");
}

void MainWindow::onLogoutClicked()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Logout");
    msgBox.setText("Are you sure you want to logout?");
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);
    msgBox.setStyleSheet(R"(
        QMessageBox { background-color: white; }
        QMessageBox QLabel { color: #2d3748; font-size: 14px; }
        QPushButton {
            background-color: #667eea; color: white; border: none;
            padding: 8px 20px; border-radius: 6px; font-size: 14px; min-width: 80px;
        }
        QPushButton:hover { background-color: #5a67d8; }
    )");

    if (msgBox.exec() == QMessageBox::Yes) {
        emit logoutRequested();
    }
}
