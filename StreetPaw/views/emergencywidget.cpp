#include "emergencywidget.h"
#include "emergencycontroller.h"
#include "emergencydialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDebug>

EmergencyWidget::EmergencyWidget(EmergencyController* controller, QWidget *parent)
    : QWidget(parent)
    , m_controller(controller)
    , m_currentUserId(-1)
{
    setupUI();
    setupStyles();
    setupConnections();
}

void EmergencyWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ===== Top Bar =====
    QHBoxLayout* topBar = new QHBoxLayout();
    topBar->setSpacing(10);

    // Filters
    m_statusFilter = new QComboBox();
    m_statusFilter->addItem("All Status", "");
    m_statusFilter->addItem("🔴 Open", "open");
    m_statusFilter->addItem("🟠 Assigned", "assigned");
    m_statusFilter->addItem("🔵 In Progress", "in_progress");
    m_statusFilter->addItem("🟢 Resolved", "resolved");
    m_statusFilter->addItem("⚫ Closed", "closed");

    m_severityFilter = new QComboBox();
    m_severityFilter->addItem("All Severity", "");
    m_severityFilter->addItem("⚪ Low", "low");
    m_severityFilter->addItem("🟡 Medium", "medium");
    m_severityFilter->addItem("🟠 High", "high");
    m_severityFilter->addItem("🔴 Critical", "critical");

    topBar->addWidget(new QLabel("Status:"));
    topBar->addWidget(m_statusFilter);
    topBar->addWidget(new QLabel("Severity:"));
    topBar->addWidget(m_severityFilter);
    topBar->addStretch();

    // Critical Alert Label
    m_criticalLabel = new QLabel();
    m_criticalLabel->setStyleSheet(
        "background-color: #fed7d7; color: #c53030; padding: 8px 15px; "
        "border-radius: 8px; font-weight: bold;"
        );
    m_criticalLabel->setVisible(false);
    topBar->addWidget(m_criticalLabel);

    mainLayout->addLayout(topBar);

    // ===== Action Buttons =====
    QHBoxLayout* actionBar = new QHBoxLayout();
    actionBar->setSpacing(10);

    m_reportBtn = new QPushButton("🚨 Report Emergency");
    m_viewBtn = new QPushButton("👁️ View");
    m_assignVetBtn = new QPushButton("👨‍⚕️ Assign Vet");
    m_updateStatusBtn = new QPushButton("📝 Update Status");
    m_closeCaseBtn = new QPushButton("✅ Close Case");
    m_refreshBtn = new QPushButton("🔄 Refresh");
    //m_refreshBtn->setFixedSize(50, 42);

    m_viewBtn->setEnabled(false);
    m_assignVetBtn->setEnabled(false);
    m_updateStatusBtn->setEnabled(false);
    m_closeCaseBtn->setEnabled(false);

    actionBar->addWidget(m_reportBtn);
    actionBar->addWidget(m_viewBtn);
    actionBar->addWidget(m_assignVetBtn);
    actionBar->addWidget(m_updateStatusBtn);
    actionBar->addWidget(m_closeCaseBtn);
    actionBar->addStretch();
    actionBar->addWidget(m_refreshBtn);

    mainLayout->addLayout(actionBar);

    // ===== Table =====
    m_table = new QTableWidget();
    m_table->setColumnCount(8);
    m_table->setHorizontalHeaderLabels({
        "ID", "Title", "Location", "Severity", "Status", "Reporter", "Assigned Vet", "Reported At"
    });

    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 50);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_table->setColumnWidth(3, 100);
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    m_table->setColumnWidth(4, 110);

    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSortingEnabled(true);

    mainLayout->addWidget(m_table);

    // ===== Bottom Bar =====
    QHBoxLayout* bottomBar = new QHBoxLayout();
    m_countLabel = new QLabel("0 cases");
    m_countLabel->setStyleSheet("color: #718096; font-size: 13px;");
    bottomBar->addWidget(m_countLabel);
    bottomBar->addStretch();

    mainLayout->addLayout(bottomBar);
}

void EmergencyWidget::setupStyles()
{
    QString style = R"(
        QComboBox {
            padding: 8px 12px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 13px;
            background-color: white;
            min-width: 130px;
            color: #2d3748;
        }
        QComboBox:focus {
            border-color: #667eea;
        }
        QComboBox::drop-down {
            border: none;
            width: 30px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 6px solid #718096;
            margin-right: 10px;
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
            padding: 10px 18px;
            border: none;
            border-radius: 8px;
            font-size: 13px;
            font-weight: bold;
        }

        #reportBtn {
            background-color: #f56565;
            color: white;
        }
        #reportBtn:hover {
            background-color: #e53e3e;
        }

        #viewBtn {
            background-color: #4299e1;
            color: white;
        }
        #viewBtn:hover:enabled {
            background-color: #3182ce;
        }
        #viewBtn:disabled {
            background-color: #cbd5e0;
        }

        #assignVetBtn {
            background-color: #9f7aea;
            color: white;
        }
        #assignVetBtn:hover:enabled {
            background-color: #805ad5;
        }
        #assignVetBtn:disabled {
            background-color: #cbd5e0;
        }

        #updateStatusBtn {
            background-color: #ed8936;
            color: white;
        }
        #updateStatusBtn:hover:enabled {
            background-color: #dd6b20;
        }
        #updateStatusBtn:disabled {
            background-color: #cbd5e0;
        }

        #closeCaseBtn {
            background-color: #48bb78;
            color: white;
        }
        #closeCaseBtn:hover:enabled {
            background-color: #38a169;
        }
        #closeCaseBtn:disabled {
            background-color: #cbd5e0;
        }

        #refreshBtn {
            background-color: #667eea;
            color: white;
            padding: 10px 12px;
            font-size: 16px;
        }
        #refreshBtn:hover {
            background-color: #5a67d8;
        }

        QTableWidget {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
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

    m_reportBtn->setObjectName("reportBtn");
    m_viewBtn->setObjectName("viewBtn");
    m_assignVetBtn->setObjectName("assignVetBtn");
    m_updateStatusBtn->setObjectName("updateStatusBtn");
    m_closeCaseBtn->setObjectName("closeCaseBtn");
    m_refreshBtn->setObjectName("refreshBtn");
}

void EmergencyWidget::setupConnections()
{
    connect(m_reportBtn, &QPushButton::clicked, this, &EmergencyWidget::onReportClicked);
    connect(m_viewBtn, &QPushButton::clicked, this, &EmergencyWidget::onViewClicked);
    connect(m_assignVetBtn, &QPushButton::clicked, this, &EmergencyWidget::onAssignVetClicked);
    connect(m_updateStatusBtn, &QPushButton::clicked, this, &EmergencyWidget::onUpdateStatusClicked);
    connect(m_closeCaseBtn, &QPushButton::clicked, this, &EmergencyWidget::onCloseClicked);
    connect(m_refreshBtn, &QPushButton::clicked, this, &EmergencyWidget::refreshData);

    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EmergencyWidget::onFilterChanged);
    connect(m_severityFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EmergencyWidget::onFilterChanged);

    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &EmergencyWidget::onTableSelectionChanged);
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, &EmergencyWidget::onTableDoubleClicked);

    if (m_controller) {
        connect(m_controller, &EmergencyController::dataChanged,
                this, &EmergencyWidget::onControllerDataChanged);
    }
}

void EmergencyWidget::refreshData()
{
    loadEmergencies();
}

void EmergencyWidget::loadEmergencies()
{
    if (!m_controller) return;

    m_emergencies = m_controller->getAllEmergencies();
    applyFilters();

    // Update critical alert
    int criticalCount = m_controller->getCriticalCount();
    if (criticalCount > 0) {
        m_criticalLabel->setText(QString("⚠️ %1 Critical Case%2!")
                                     .arg(criticalCount).arg(criticalCount > 1 ? "s" : ""));
        m_criticalLabel->setVisible(true);
    } else {
        m_criticalLabel->setVisible(false);
    }
}

void EmergencyWidget::applyFilters()
{
    m_filteredEmergencies = m_emergencies;

    // Status filter
    QString status = m_statusFilter->currentData().toString();
    if (!status.isEmpty()) {
        QList<EmergencyCase> temp;
        for (const EmergencyCase& e : m_filteredEmergencies) {
            if (EmergencyCase::statusToString(e.getStatus()) == status) {
                temp.append(e);
            }
        }
        m_filteredEmergencies = temp;
    }

    // Severity filter
    QString severity = m_severityFilter->currentData().toString();
    if (!severity.isEmpty()) {
        QList<EmergencyCase> temp;
        for (const EmergencyCase& e : m_filteredEmergencies) {
            if (EmergencyCase::severityToString(e.getSeverity()) == severity) {
                temp.append(e);
            }
        }
        m_filteredEmergencies = temp;
    }

    populateTable(m_filteredEmergencies);
}

void EmergencyWidget::onFilterChanged()
{
    applyFilters();
}

void EmergencyWidget::populateTable(const QList<EmergencyCase>& cases)
{
    m_table->setSortingEnabled(false);
    m_table->setRowCount(0);
    m_table->setRowCount(cases.count());

    for (int i = 0; i < cases.count(); ++i) {
        const EmergencyCase& ec = cases[i];

        // ID
        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, ec.getId());
        idItem->setData(Qt::UserRole, ec.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(i, 0, idItem);

        // Title
        m_table->setItem(i, 1, new QTableWidgetItem(ec.getTitle()));

        // Location
        m_table->setItem(i, 2, new QTableWidgetItem(ec.getLocation()));

        // Severity
        QString sevText;
        QColor sevColor;
        switch (ec.getSeverity()) {
        case EmergencyCase::Severity::Low:
            sevText = "⚪ Low";
            sevColor = QColor("#718096");
            break;
        case EmergencyCase::Severity::Medium:
            sevText = "🟡 Medium";
            sevColor = QColor("#d69e2e");
            break;
        case EmergencyCase::Severity::High:
            sevText = "🟠 High";
            sevColor = QColor("#ed8936");
            break;
        case EmergencyCase::Severity::Critical:
            sevText = "🔴 Critical";
            sevColor = QColor("#e53e3e");
            break;
        }
        QTableWidgetItem* sevItem = new QTableWidgetItem(sevText);
        sevItem->setForeground(sevColor);
        m_table->setItem(i, 3, sevItem);

        // Status
        QString statusText;
        QColor statusColor;
        switch (ec.getStatus()) {
        case EmergencyCase::Status::Open:
            statusText = "🔴 Open";
            statusColor = QColor("#e53e3e");
            break;
        case EmergencyCase::Status::Assigned:
            statusText = "🟠 Assigned";
            statusColor = QColor("#ed8936");
            break;
        case EmergencyCase::Status::InProgress:
            statusText = "🔵 In Progress";
            statusColor = QColor("#4299e1");
            break;
        case EmergencyCase::Status::Resolved:
            statusText = "🟢 Resolved";
            statusColor = QColor("#48bb78");
            break;
        case EmergencyCase::Status::Closed:
            statusText = "⚫ Closed";
            statusColor = QColor("#718096");
            break;
        }
        QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(statusColor);
        m_table->setItem(i, 4, statusItem);

        // Reporter (simplified - would need user lookup)
        m_table->setItem(i, 5, new QTableWidgetItem(QString("User #%1").arg(ec.getReporterId())));

        // Assigned Vet
        QString vetText = ec.getAssignedVetId() > 0
                              ? QString("Vet #%1").arg(ec.getAssignedVetId())
                              : "Not Assigned";
        m_table->setItem(i, 6, new QTableWidgetItem(vetText));

        // Reported At
        m_table->setItem(i, 7, new QTableWidgetItem(
                                   ec.getReportedAt().toString("yyyy-MM-dd hh:mm")));
    }

    m_table->setSortingEnabled(true);
    m_countLabel->setText(QString("%1 case%2").arg(cases.count()).arg(cases.count() != 1 ? "s" : ""));
    updateButtonStates();
}

void EmergencyWidget::updateButtonStates()
{
    bool hasSelection = m_table->currentRow() >= 0;
    bool isAdmin = (m_currentUserRole == "admin");
    bool isVet = (m_currentUserRole == "volunteer_vet");

    m_viewBtn->setEnabled(hasSelection);
    m_assignVetBtn->setEnabled(hasSelection && isAdmin);
    m_updateStatusBtn->setEnabled(hasSelection && (isAdmin || isVet));
    m_closeCaseBtn->setEnabled(hasSelection && (isAdmin || isVet));
}

void EmergencyWidget::onTableSelectionChanged()
{
    updateButtonStates();
}

int EmergencyWidget::getSelectedCaseId()
{
    int row = m_table->currentRow();
    if (row < 0) return -1;

    QTableWidgetItem* item = m_table->item(row, 0);
    if (!item) return -1;

    return item->data(Qt::UserRole).toInt();
}

void EmergencyWidget::onReportClicked()
{
    showReportDialog();
}

void EmergencyWidget::onViewClicked()
{
    int caseId = getSelectedCaseId();
    if (caseId < 0) return;

    auto ec = m_controller->getEmergencyById(caseId);
    if (ec.has_value()) {
        EmergencyCase e = ec.value();
        showDetailDialog(&e);
    }
}

void EmergencyWidget::onAssignVetClicked()
{
    int caseId = getSelectedCaseId();
    if (caseId < 0) return;

    bool ok;
    int vetId = QInputDialog::getInt(this, "Assign Veterinarian",
                                     "Enter Vet User ID:", 1, 1, 9999, 1, &ok);

    if (ok) {
        if (m_controller->assignVet(caseId, vetId)) {
            QMessageBox::information(this, "Success", "Veterinarian assigned successfully.");
        } else {
            QMessageBox::critical(this, "Error", "Failed to assign veterinarian.");
        }
    }
}

void EmergencyWidget::onUpdateStatusClicked()
{
    int caseId = getSelectedCaseId();
    if (caseId < 0) return;

    QStringList statuses;
    statuses << "Open" << "Assigned" << "In Progress" << "Resolved" << "Closed";

    bool ok;
    QString status = QInputDialog::getItem(this, "Update Status",
                                           "Select new status:", statuses, 0, false, &ok);

    if (ok && !status.isEmpty()) {
        auto ec = m_controller->getEmergencyById(caseId);
        if (ec.has_value()) {
            EmergencyCase e = ec.value();

            if (status == "Open") e.setStatus(EmergencyCase::Status::Open);
            else if (status == "Assigned") e.setStatus(EmergencyCase::Status::Assigned);
            else if (status == "In Progress") e.setStatus(EmergencyCase::Status::InProgress);
            else if (status == "Resolved") e.setStatus(EmergencyCase::Status::Resolved);
            else if (status == "Closed") e.setStatus(EmergencyCase::Status::Closed);

            if (m_controller->updateEmergency(e)) {
                QMessageBox::information(this, "Success", "Status updated successfully.");
            } else {
                QMessageBox::critical(this, "Error", "Failed to update status.");
            }
        }
    }
}

void EmergencyWidget::onCloseClicked()
{
    int caseId = getSelectedCaseId();
    if (caseId < 0) return;

    bool ok;
    QString notes = QInputDialog::getMultiLineText(this, "Close Case",
                                                   "Enter resolution notes:", "", &ok);

    if (ok) {
        if (m_controller->closeCase(caseId, notes)) {
            QMessageBox::information(this, "Success", "Case closed successfully.");
        } else {
            QMessageBox::critical(this, "Error", "Failed to close case.");
        }
    }
}

void EmergencyWidget::onTableDoubleClicked(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
    onViewClicked();
}

void EmergencyWidget::onControllerDataChanged()
{
    loadEmergencies();
}

void EmergencyWidget::showReportDialog()
{
    EmergencyDialog dialog(m_controller, nullptr, this);
    dialog.setCurrentUserId(m_currentUserId);
    dialog.exec();
}

void EmergencyWidget::showDetailDialog(EmergencyCase* emergency)
{
    EmergencyDialog dialog(m_controller, emergency, this);
    dialog.setCurrentUserId(m_currentUserId);
    dialog.exec();
}
