#include "adoptionwidget.h"
#include "adoptioncontroller.h"
#include "animalcontroller.h"
#include "adoptionrepository.h"
#include "notificationservice.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QDialogButtonBox>
#include <QDebug>
#include <QFile>
#include <QPixmap>

AdoptionWidget::AdoptionWidget(AdoptionController* adoptionController,
                               AnimalController* animalController,
                               QWidget *parent)
    : QWidget(parent)
    , m_adoptionController(adoptionController)
    , m_animalController(animalController)
    , m_currentUserId(-1)
{
    setupUI();
    setupStyles();
    setupConnections();
}

void AdoptionWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    m_tabWidget = new QTabWidget();

    QWidget* adoptableTab = new QWidget();
    QVBoxLayout* adoptableLayout = new QVBoxLayout(adoptableTab);
    adoptableLayout->setSpacing(15);

    QLabel* infoBanner = new QLabel(
        "These animals are looking for a loving home! "
        "Click on an animal and press 'Apply to Adopt' to submit your application."
        );
    infoBanner->setWordWrap(true);
    infoBanner->setStyleSheet(
        "background-color: #ebf8ff; color: #2b6cb0; padding: 15px; "
        "border-radius: 10px; font-size: 14px;"
        );
    adoptableLayout->addWidget(infoBanner);

    QHBoxLayout* adoptableTopBar = new QHBoxLayout();

    m_applyBtn = new QPushButton("Apply to Adopt");
    m_refreshAdoptableBtn = new QPushButton("Refresh");
    m_refreshAdoptableBtn->setFixedSize(100, 42);

    m_applyBtn->setEnabled(false);

    adoptableTopBar->addWidget(m_applyBtn);
    adoptableTopBar->addStretch();
    adoptableTopBar->addWidget(m_refreshAdoptableBtn);

    adoptableLayout->addLayout(adoptableTopBar);

    m_adoptableTable = new QTableWidget();
    m_adoptableTable->setColumnCount(7);
    m_adoptableTable->setHorizontalHeaderLabels({
        "ID", "Photo", "Name", "Species", "Breed", "Age", "Location"
    });
    m_adoptableTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_adoptableTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_adoptableTable->setColumnWidth(0, 50);
    m_adoptableTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    m_adoptableTable->setColumnWidth(1, 60);
    m_adoptableTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_adoptableTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_adoptableTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_adoptableTable->setAlternatingRowColors(true);
    m_adoptableTable->verticalHeader()->setVisible(false);
    m_adoptableTable->setIconSize(QSize(45, 45));

    adoptableLayout->addWidget(m_adoptableTable);

    QHBoxLayout* adoptableBottomBar = new QHBoxLayout();
    m_adoptableCountLabel = new QLabel("0 animals available");
    m_adoptableCountLabel->setStyleSheet("color: #718096; font-size: 13px;");
    adoptableBottomBar->addWidget(m_adoptableCountLabel);
    adoptableBottomBar->addStretch();
    adoptableLayout->addLayout(adoptableBottomBar);

    m_tabWidget->addTab(adoptableTab, "Adoptable Animals");

    QWidget* applicationsTab = new QWidget();
    QVBoxLayout* applicationsLayout = new QVBoxLayout(applicationsTab);
    applicationsLayout->setSpacing(15);

    QHBoxLayout* appTopBar = new QHBoxLayout();

    QLabel* filterLabel = new QLabel("Status:");
    m_statusFilter = new QComboBox();
    m_statusFilter->addItem("All Applications", "");
    m_statusFilter->addItem("Pending", "pending");
    m_statusFilter->addItem("Under Review", "under_review");
    m_statusFilter->addItem("Approved", "approved");
    m_statusFilter->addItem("Rejected", "rejected");
    m_statusFilter->addItem("Withdrawn", "withdrawn");

    appTopBar->addWidget(filterLabel);
    appTopBar->addWidget(m_statusFilter);
    appTopBar->addStretch();

    m_viewApplicationBtn = new QPushButton("View");
    m_approveBtn = new QPushButton("Approve");
    m_rejectBtn = new QPushButton("Reject");
    m_refreshApplicationsBtn = new QPushButton("Refresh");
    m_refreshApplicationsBtn->setFixedSize(80, 42);

    m_viewApplicationBtn->setEnabled(false);
    m_approveBtn->setEnabled(false);
    m_rejectBtn->setEnabled(false);

    appTopBar->addWidget(m_viewApplicationBtn);
    appTopBar->addWidget(m_approveBtn);
    appTopBar->addWidget(m_rejectBtn);
    appTopBar->addWidget(m_refreshApplicationsBtn);

    applicationsLayout->addLayout(appTopBar);

    m_applicationsTable = new QTableWidget();
    m_applicationsTable->setColumnCount(6);
    m_applicationsTable->setHorizontalHeaderLabels({
        "ID", "Animal", "Applicant", "Status", "Applied At", "Reviewed By"
    });
    m_applicationsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_applicationsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_applicationsTable->setColumnWidth(0, 50);
    m_applicationsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_applicationsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_applicationsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_applicationsTable->setAlternatingRowColors(true);
    m_applicationsTable->verticalHeader()->setVisible(false);

    applicationsLayout->addWidget(m_applicationsTable);

    QHBoxLayout* appBottomBar = new QHBoxLayout();
    m_applicationsCountLabel = new QLabel("0 applications");
    m_applicationsCountLabel->setStyleSheet("color: #718096; font-size: 13px;");
    appBottomBar->addWidget(m_applicationsCountLabel);
    appBottomBar->addStretch();
    applicationsLayout->addLayout(appBottomBar);

    m_tabWidget->addTab(applicationsTab, "My Applications");

    mainLayout->addWidget(m_tabWidget);
}

void AdoptionWidget::setupStyles()
{
    QString style = R"(
        QTabWidget::pane {
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            background-color: white;
        }
        QTabBar::tab {
            padding: 12px 25px;
            margin-right: 5px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
            background-color: #e2e8f0;
            color: #4a5568;
            font-weight: bold;
        }
        QTabBar::tab:selected {
            background-color: white;
            color: #667eea;
        }
        QTabBar::tab:hover:!selected {
            background-color: #edf2f7;
        }

        QComboBox {
            padding: 8px 12px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 13px;
            background-color: white;
            min-width: 150px;
            color: #2d3748;
        }
        QComboBox:focus {
            border-color: #667eea;
        }
        QComboBox::drop-down {
            border: none;
            width: 30px;
        }
        QComboBox QAbstractItemView {
            background-color: white;
            border: 1px solid #cbd5e0;
            border-radius: 4px;
            padding: 4px;
            outline: none;
        }
        QComboBox QAbstractItemView::item {
            padding: 8px 12px;
            min-height: 28px;
            color: #2d3748;
            background-color: white;
            border-radius: 4px;
            margin: 2px 4px;
        }
        QComboBox QAbstractItemView::item:hover {
            background-color: #e2e8f0;
            color: #1a202c;
        }
        QComboBox QAbstractItemView::item:selected {
            background-color: #667eea;
            color: white;
        }

        QPushButton {
            padding: 10px 20px;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        #applyBtn {
            background-color: #667eea;
            color: white;
        }
        #applyBtn:hover:enabled {
            background-color: #5a67d8;
        }
        #applyBtn:disabled {
            background-color: #cbd5e0;
        }

        #viewApplicationBtn {
            background-color: #4299e1;
            color: white;
        }
        #viewApplicationBtn:hover:enabled {
            background-color: #3182ce;
        }
        #viewApplicationBtn:disabled {
            background-color: #cbd5e0;
        }

        #approveBtn {
            background-color: #48bb78;
            color: white;
        }
        #approveBtn:hover:enabled {
            background-color: #38a169;
        }
        #approveBtn:disabled {
            background-color: #cbd5e0;
        }

        #rejectBtn {
            background-color: #f56565;
            color: white;
        }
        #rejectBtn:hover:enabled {
            background-color: #e53e3e;
        }
        #rejectBtn:disabled {
            background-color: #cbd5e0;
        }

        #refreshAdoptableBtn, #refreshApplicationsBtn {
            background-color: #4299e1;
            color: white;
            font-size: 14px;
        }
        #refreshAdoptableBtn:hover, #refreshApplicationsBtn:hover {
            background-color: #3182ce;
        }

        QTableWidget {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 8px;
            gridline-color: #edf2f7;
        }
        QTableWidget::item {
            padding: 8px;
        }
        QTableWidget::item:selected {
            background-color: #667eea;
            color: white;
        }
        QTableWidget::item:focus {
            background-color: #667eea;
            color: white;
        }
        QHeaderView::section {
            background-color: #f7fafc;
            padding: 10px;
            border: none;
            border-bottom: 2px solid #e2e8f0;
            font-weight: bold;
            color: #4a5568;
        }
    )";

    setStyleSheet(style);

    m_applyBtn->setObjectName("applyBtn");
    m_viewApplicationBtn->setObjectName("viewApplicationBtn");
    m_approveBtn->setObjectName("approveBtn");
    m_rejectBtn->setObjectName("rejectBtn");
    m_refreshAdoptableBtn->setObjectName("refreshAdoptableBtn");
    m_refreshApplicationsBtn->setObjectName("refreshApplicationsBtn");
}

void AdoptionWidget::setupConnections()
{
    connect(m_applyBtn, &QPushButton::clicked, this, &AdoptionWidget::onApplyClicked);
    connect(m_viewApplicationBtn, &QPushButton::clicked, this, &AdoptionWidget::onViewApplicationClicked);
    connect(m_approveBtn, &QPushButton::clicked, this, &AdoptionWidget::onApproveClicked);
    connect(m_rejectBtn, &QPushButton::clicked, this, &AdoptionWidget::onRejectClicked);
    connect(m_refreshAdoptableBtn, &QPushButton::clicked, this, &AdoptionWidget::loadAdoptableAnimals);
    connect(m_refreshApplicationsBtn, &QPushButton::clicked, this, &AdoptionWidget::loadApplications);

    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AdoptionWidget::onFilterChanged);

    connect(m_adoptableTable, &QTableWidget::itemSelectionChanged,
            this, &AdoptionWidget::onAdoptableTableSelectionChanged);
    connect(m_applicationsTable, &QTableWidget::itemSelectionChanged,
            this, &AdoptionWidget::onApplicationsTableSelectionChanged);
    connect(m_adoptableTable, &QTableWidget::cellDoubleClicked,
            this, &AdoptionWidget::onAdoptableTableDoubleClicked);
}

void AdoptionWidget::refreshData()
{
    loadAdoptableAnimals();
    loadApplications();
}

void AdoptionWidget::loadAdoptableAnimals()
{
    if (!m_animalController) return;

    m_adoptableAnimals = m_animalController->getAdoptableAnimals();
    populateAdoptableTable(m_adoptableAnimals);
}

void AdoptionWidget::loadApplications()
{
    QString statusFilter = m_statusFilter->currentData().toString();

    if (m_currentUserRole == "admin") {
        if (statusFilter.isEmpty()) {
            m_applications = AdoptionRepository::instance().findAll();
        } else {
            m_applications = AdoptionRepository::instance().findByStatus(
                AdoptionApplication::statusFromString(statusFilter));
        }
    } else {
        m_applications = AdoptionRepository::instance().findByApplicantId(m_currentUserId);

        if (!statusFilter.isEmpty()) {
            QList<AdoptionApplication> filtered;
            for (const AdoptionApplication& app : m_applications) {
                if (AdoptionApplication::statusToString(app.getStatus()) == statusFilter) {
                    filtered.append(app);
                }
            }
            m_applications = filtered;
        }
    }

    populateApplicationsTable(m_applications);
}

void AdoptionWidget::populateAdoptableTable(const QList<Animal>& animals)
{
    m_adoptableTable->setRowCount(0);
    m_adoptableTable->setRowCount(animals.count());

    for (int i = 0; i < animals.count(); ++i) {
        const Animal& animal = animals[i];
        m_adoptableTable->setRowHeight(i, 55);

        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, animal.getId());
        idItem->setData(Qt::UserRole, animal.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_adoptableTable->setItem(i, 0, idItem);

        QTableWidgetItem* photoItem = new QTableWidgetItem();
        QString photoPath = animal.getPhoto();
        if (!photoPath.isEmpty() && QFile::exists(photoPath)) {
            QPixmap pixmap(photoPath);
            if (!pixmap.isNull()) {
                QPixmap scaled = pixmap.scaled(45, 45, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                photoItem->setData(Qt::DecorationRole, scaled);
            }
        } else {
            photoItem->setText("-");
            photoItem->setTextAlignment(Qt::AlignCenter);
            photoItem->setForeground(QColor("#a0aec0"));
        }
        m_adoptableTable->setItem(i, 1, photoItem);

        QTableWidgetItem* nameItem = new QTableWidgetItem(animal.getName());
        nameItem->setFont(QFont("", -1, QFont::Bold));
        m_adoptableTable->setItem(i, 2, nameItem);

        QString speciesText = animal.getSpeciesId() == 1 ? "Cat" : "Dog";
        m_adoptableTable->setItem(i, 3, new QTableWidgetItem(speciesText));

        m_adoptableTable->setItem(i, 4, new QTableWidgetItem(animal.getBreed()));

        m_adoptableTable->setItem(i, 5, new QTableWidgetItem(animal.getAgeEstimate()));

        m_adoptableTable->setItem(i, 6, new QTableWidgetItem(animal.getLocation()));
    }

    m_adoptableCountLabel->setText(QString("%1 animal%2 available for adoption")
                                       .arg(animals.count()).arg(animals.count() != 1 ? "s" : ""));
}

void AdoptionWidget::populateApplicationsTable(const QList<AdoptionApplication>& applications)
{
    m_applicationsTable->setRowCount(0);
    m_applicationsTable->setRowCount(applications.count());

    for (int i = 0; i < applications.count(); ++i) {
        const AdoptionApplication& app = applications[i];

        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, app.getId());
        idItem->setData(Qt::UserRole, app.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_applicationsTable->setItem(i, 0, idItem);

        QString animalName = "Unknown";
        if (m_animalController) {
            auto animal = m_animalController->getAnimalById(app.getAnimalId());
            if (animal.has_value()) {
                animalName = animal->getName();
            }
        }
        m_applicationsTable->setItem(i, 1, new QTableWidgetItem(animalName));

        QString applicantName = app.getApplicantName().isEmpty()
                                    ? QString("User #%1").arg(app.getApplicantId())
                                    : app.getApplicantName();
        m_applicationsTable->setItem(i, 2, new QTableWidgetItem(applicantName));

        QString statusText;
        QColor statusColor;
        switch (app.getStatus()) {
        case AdoptionApplication::Status::Pending:
            statusText = "Pending";
            statusColor = QColor("#d69e2e");
            break;
        case AdoptionApplication::Status::UnderReview:
            statusText = "Under Review";
            statusColor = QColor("#4299e1");
            break;
        case AdoptionApplication::Status::Approved:
            statusText = "Approved";
            statusColor = QColor("#48bb78");
            break;
        case AdoptionApplication::Status::Rejected:
            statusText = "Rejected";
            statusColor = QColor("#f56565");
            break;
        case AdoptionApplication::Status::Withdrawn:
            statusText = "Withdrawn";
            statusColor = QColor("#718096");
            break;
        }
        QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(statusColor);
        m_applicationsTable->setItem(i, 3, statusItem);

        m_applicationsTable->setItem(i, 4, new QTableWidgetItem(
                                               app.getAppliedAt().toString("yyyy-MM-dd hh:mm")));

        QString reviewedBy = app.getReviewedBy() > 0
                                 ? QString("Admin #%1").arg(app.getReviewedBy())
                                 : "-";
        m_applicationsTable->setItem(i, 5, new QTableWidgetItem(reviewedBy));
    }

    m_applicationsCountLabel->setText(QString("%1 application%2")
                                          .arg(applications.count()).arg(applications.count() != 1 ? "s" : ""));
}

void AdoptionWidget::updateButtonStates()
{
    bool hasAdoptableSelection = m_adoptableTable->currentRow() >= 0;
    m_applyBtn->setEnabled(hasAdoptableSelection);

    bool hasAppSelection = m_applicationsTable->currentRow() >= 0;
    bool isAdmin = (m_currentUserRole == "admin");

    m_viewApplicationBtn->setEnabled(hasAppSelection);
    m_approveBtn->setEnabled(hasAppSelection && isAdmin);
    m_rejectBtn->setEnabled(hasAppSelection && isAdmin);
}

void AdoptionWidget::onAdoptableTableSelectionChanged()
{
    updateButtonStates();
}

void AdoptionWidget::onApplicationsTableSelectionChanged()
{
    updateButtonStates();
}

int AdoptionWidget::getSelectedAnimalId()
{
    int row = m_adoptableTable->currentRow();
    if (row < 0) return -1;

    QTableWidgetItem* item = m_adoptableTable->item(row, 0);
    return item ? item->data(Qt::UserRole).toInt() : -1;
}

int AdoptionWidget::getSelectedApplicationId()
{
    int row = m_applicationsTable->currentRow();
    if (row < 0) return -1;

    QTableWidgetItem* item = m_applicationsTable->item(row, 0);
    return item ? item->data(Qt::UserRole).toInt() : -1;
}

void AdoptionWidget::onApplyClicked()
{
    int animalId = getSelectedAnimalId();
    if (animalId < 0) return;

    if (AdoptionRepository::instance().hasActiveApplication(animalId, m_currentUserId)) {
        QMessageBox::warning(this, "Already Applied",
                             "You already have an active application for this animal.");
        return;
    }

    showApplicationDialog(animalId);
}

void AdoptionWidget::onViewApplicationClicked()
{
    int appId = getSelectedApplicationId();
    if (appId < 0) return;

    auto appOpt = AdoptionRepository::instance().findById(appId);
    if (!appOpt.has_value()) return;

    AdoptionApplication app = appOpt.value();

    QString animalName = "Unknown";
    if (m_animalController) {
        auto animal = m_animalController->getAnimalById(app.getAnimalId());
        if (animal.has_value()) {
            animalName = animal->getName();
        }
    }

    QString details = QString(
                          "Application #%1\n\n"
                          "Animal: %2\n"
                          "Applicant: %3\n"
                          "Phone: %4\n"
                          "Address: %5\n"
                          "Home Type: %6\n\n"
                          "Experience:\n%7\n\n"
                          "Reason for Adoption:\n%8\n\n"
                          "Status: %9\n"
                          "Applied: %10"
                          ).arg(app.getId())
                          .arg(animalName)
                          .arg(app.getApplicantName())
                          .arg(app.getApplicantPhone())
                          .arg(app.getApplicantAddress())
                          .arg(app.getHomeType())
                          .arg(app.getExperience().isEmpty() ? "Not provided" : app.getExperience())
                          .arg(app.getApplicationText().isEmpty() ? "Not provided" : app.getApplicationText())
                          .arg(AdoptionApplication::statusToString(app.getStatus()))
                          .arg(app.getAppliedAt().toString("yyyy-MM-dd hh:mm"));

    if (app.getReviewedBy() > 0) {
        details += QString("\nReviewed: %1").arg(app.getReviewedAt().toString("yyyy-MM-dd hh:mm"));
    }

    if (!app.getRejectionReason().isEmpty()) {
        details += QString("\n\nRejection Reason:\n%1").arg(app.getRejectionReason());
    }

    QMessageBox::information(this, "Application Details", details);
}

void AdoptionWidget::onApproveClicked()
{
    int appId = getSelectedApplicationId();
    if (appId < 0) return;

    auto appOpt = AdoptionRepository::instance().findById(appId);
    if (!appOpt.has_value()) return;

    AdoptionApplication app = appOpt.value();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Approve Application");
    msgBox.setText("Are you sure you want to approve this adoption application?");
    msgBox.setInformativeText("The applicant will be notified and the animal will be marked as adopted.");
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);

    if (msgBox.exec() == QMessageBox::Yes) {
        app.setStatus(AdoptionApplication::Status::Approved);
        app.setReviewedBy(m_currentUserId);
        app.setReviewedAt(QDateTime::currentDateTime());

        if (AdoptionRepository::instance().update(app)) {
            QString animalName = "the animal";
            if (m_animalController) {
                auto animal = m_animalController->getAnimalById(app.getAnimalId());
                if (animal.has_value()) {
                    animalName = animal->getName();
                }
            }

            NotificationService::instance().notifyAdoptionApproved(
                app.getApplicantId(), appId, animalName);

            QMessageBox::information(this, "Success", "Application approved successfully!");
            loadApplications();
            loadAdoptableAnimals();
        } else {
            QMessageBox::critical(this, "Error", "Failed to approve application.");
        }
    }
}

void AdoptionWidget::onRejectClicked()
{
    int appId = getSelectedApplicationId();
    if (appId < 0) return;

    auto appOpt = AdoptionRepository::instance().findById(appId);
    if (!appOpt.has_value()) return;

    AdoptionApplication app = appOpt.value();

    bool ok;
    QString reason = QInputDialog::getText(this, "Reject Application",
                                           "Please provide a reason for rejection:",
                                           QLineEdit::Normal, "", &ok);

    if (ok) {
        app.setStatus(AdoptionApplication::Status::Rejected);
        app.setReviewedBy(m_currentUserId);
        app.setReviewedAt(QDateTime::currentDateTime());
        app.setRejectionReason(reason);

        if (AdoptionRepository::instance().update(app)) {
            QString animalName = "the animal";
            if (m_animalController) {
                auto animal = m_animalController->getAnimalById(app.getAnimalId());
                if (animal.has_value()) {
                    animalName = animal->getName();
                }
            }

            NotificationService::instance().notifyAdoptionRejected(
                app.getApplicantId(), appId, animalName);

            QMessageBox::information(this, "Success", "Application rejected.");
            loadApplications();
        } else {
            QMessageBox::critical(this, "Error", "Failed to reject application.");
        }
    }
}

void AdoptionWidget::onFilterChanged()
{
    loadApplications();
}

void AdoptionWidget::onAdoptableTableDoubleClicked(int row, int column)
{
    if (column == 1) {
        int animalId = getSelectedAnimalId();
        if (animalId < 0) return;

        auto animal = m_animalController->getAnimalById(animalId);
        if (!animal.has_value()) return;

        QString photoPath = animal->getPhoto();
        if (photoPath.isEmpty() || !QFile::exists(photoPath)) {
            QMessageBox::information(this, "No Photo", "This animal doesn't have a photo.");
            return;
        }

        QDialog photoDialog(this);
        photoDialog.setWindowTitle(QString("Photo: %1").arg(animal->getName()));
        photoDialog.setMinimumSize(400, 400);

        QVBoxLayout* layout = new QVBoxLayout(&photoDialog);
        layout->setContentsMargins(10, 10, 10, 10);

        QLabel* photoLabel = new QLabel();
        QPixmap pixmap(photoPath);
        if (!pixmap.isNull()) {
            QPixmap scaled = pixmap.scaled(500, 500, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            photoLabel->setPixmap(scaled);
            photoLabel->setAlignment(Qt::AlignCenter);
        }

        layout->addWidget(photoLabel);

        QPushButton* closeBtn = new QPushButton("Close");
        closeBtn->setStyleSheet(
            "background-color: #667eea; color: white; padding: 10px 30px; "
            "border: none; border-radius: 6px; font-weight: bold;"
            );
        closeBtn->setFixedWidth(100);

        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->addStretch();
        btnLayout->addWidget(closeBtn);
        btnLayout->addStretch();
        layout->addLayout(btnLayout);

        connect(closeBtn, &QPushButton::clicked, &photoDialog, &QDialog::accept);

        photoDialog.exec();
    } else {
        onApplyClicked();
    }
}

void AdoptionWidget::showApplicationDialog(int animalId)
{
    auto animal = m_animalController->getAnimalById(animalId);
    if (!animal.has_value()) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Adoption Application");
    dialog.setFixedSize(500, 520);
    dialog.setStyleSheet("QDialog { background-color: #f7fafc; }");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setSpacing(15);
    layout->setContentsMargins(25, 20, 25, 20);

    QLabel* title = new QLabel(QString("Apply to Adopt: %1").arg(animal->getName()));
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #2d3748;");
    layout->addWidget(title);

    QLabel* animalInfo = new QLabel(QString("%1 - %2 - %3")
                                        .arg(animal->getSpeciesId() == 1 ? "Cat" : "Dog")
                                        .arg(animal->getBreed())
                                        .arg(animal->getAgeEstimate()));
    animalInfo->setStyleSheet("color: #718096; font-size: 14px; margin-bottom: 10px;");
    layout->addWidget(animalInfo);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(12);

    QLineEdit* nameInput = new QLineEdit();
    nameInput->setPlaceholderText("Your full name");
    nameInput->setStyleSheet("padding: 10px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Full Name *:", nameInput);

    QLineEdit* phoneInput = new QLineEdit();
    phoneInput->setPlaceholderText("Your phone number");
    phoneInput->setStyleSheet("padding: 10px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Phone *:", phoneInput);

    QLineEdit* addressInput = new QLineEdit();
    addressInput->setPlaceholderText("Your home address");
    addressInput->setStyleSheet("padding: 10px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Address *:", addressInput);

    QComboBox* homeTypeCombo = new QComboBox();
    homeTypeCombo->addItem("House with yard");
    homeTypeCombo->addItem("Apartment");
    homeTypeCombo->addItem("Farm/Rural");
    homeTypeCombo->setStyleSheet("padding: 10px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Home Type:", homeTypeCombo);

    QTextEdit* experienceInput = new QTextEdit();
    experienceInput->setPlaceholderText("Do you have experience with pets?");
    experienceInput->setMaximumHeight(60);
    experienceInput->setStyleSheet("padding: 8px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Experience:", experienceInput);

    QTextEdit* reasonInput = new QTextEdit();
    reasonInput->setPlaceholderText("Why do you want to adopt this animal?");
    reasonInput->setMaximumHeight(80);
    reasonInput->setStyleSheet("padding: 8px; border: 1px solid #e2e8f0; border-radius: 6px;");
    form->addRow("Reason *:", reasonInput);

    layout->addLayout(form);

    QDialogButtonBox* buttons = new QDialogButtonBox();
    QPushButton* submitBtn = new QPushButton("Submit Application");
    QPushButton* cancelBtn = new QPushButton("Cancel");

    submitBtn->setStyleSheet(
        "background-color: #667eea; color: white; padding: 12px 25px; "
        "border: none; border-radius: 8px; font-weight: bold;"
        );
    cancelBtn->setStyleSheet(
        "background-color: #e2e8f0; color: #4a5568; padding: 12px 25px; "
        "border: none; border-radius: 8px; font-weight: bold;"
        );

    buttons->addButton(cancelBtn, QDialogButtonBox::RejectRole);
    buttons->addButton(submitBtn, QDialogButtonBox::AcceptRole);

    layout->addStretch();
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, [&]() {
        if (nameInput->text().trimmed().isEmpty() ||
            phoneInput->text().trimmed().isEmpty() ||
            addressInput->text().trimmed().isEmpty() ||
            reasonInput->toPlainText().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, "Validation Error",
                                 "Please fill in all required fields.");
            return;
        }

        AdoptionApplication app;
        app.setAnimalId(animalId);
        app.setApplicantId(m_currentUserId);
        app.setApplicantName(nameInput->text().trimmed());
        app.setApplicantPhone(phoneInput->text().trimmed());
        app.setApplicantAddress(addressInput->text().trimmed());
        app.setHomeType(homeTypeCombo->currentText());
        app.setExperience(experienceInput->toPlainText().trimmed());
        app.setApplicationText(reasonInput->toPlainText().trimmed());
        app.setStatus(AdoptionApplication::Status::Pending);
        app.setAppliedAt(QDateTime::currentDateTime());

        int appId = AdoptionRepository::instance().create(app);

        if (appId > 0) {
            NotificationService::instance().notifyAdoptionSubmitted(
                m_currentUserId, appId, animal->getName());

            QMessageBox::information(&dialog, "Success",
                                     "Your adoption application has been submitted!\n\n"
                                     "We will review your application and contact you soon.");
            dialog.accept();

            loadApplications();
        } else {
            QMessageBox::critical(&dialog, "Error",
                                  "Failed to submit application. Please try again.");
        }
    });

    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    dialog.exec();
}
