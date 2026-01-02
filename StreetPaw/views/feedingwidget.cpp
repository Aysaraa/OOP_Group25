#include "feedingwidget.h"
#include "feedingcontroller.h"
#include "feedingspotdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDebug>

FeedingWidget::FeedingWidget(FeedingController* controller, QWidget *parent)
    : QWidget(parent)
    , m_controller(controller)
    , m_currentUserId(-1)
{
    setupUI();
    setupStyles();
    setupConnections();
}

void FeedingWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // Tab Widget
    m_tabWidget = new QTabWidget();

    // ===== Feeding Spots Tab =====
    QWidget* spotsTab = new QWidget();
    QVBoxLayout* spotsLayout = new QVBoxLayout(spotsTab);
    spotsLayout->setSpacing(15);

    // Spots Top Bar
    QHBoxLayout* spotsTopBar = new QHBoxLayout();

    m_addSpotBtn = new QPushButton("➕ Add Spot");
    m_editSpotBtn = new QPushButton("✏️ Edit");
    m_deleteSpotBtn = new QPushButton("🗑️ Delete");
    m_quickFeedBtn = new QPushButton("⚡ Quick Feed");
    m_logFeedingBtn = new QPushButton("📝 Log Feeding");
    m_refreshSpotsBtn = new QPushButton("🔄 Refresh");
    //m_refreshSpotsBtn->setFixedSize(50, 42);


    m_editSpotBtn->setEnabled(false);
    m_deleteSpotBtn->setEnabled(false);
    m_quickFeedBtn->setEnabled(false);
    m_logFeedingBtn->setEnabled(false);

    spotsTopBar->addWidget(m_addSpotBtn);
    spotsTopBar->addWidget(m_editSpotBtn);
    spotsTopBar->addWidget(m_deleteSpotBtn);
    spotsTopBar->addStretch();
    spotsTopBar->addWidget(m_quickFeedBtn);
    spotsTopBar->addWidget(m_logFeedingBtn);
    spotsTopBar->addWidget(m_refreshSpotsBtn);

    spotsLayout->addLayout(spotsTopBar);

    // Spots Table
    m_spotsTable = new QTableWidget();
    m_spotsTable->setColumnCount(7);
    m_spotsTable->setHorizontalHeaderLabels({
        "ID", "Name", "Location", "Capacity", "Last Feeding", "Status", "Active"
    });
    m_spotsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_spotsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_spotsTable->setColumnWidth(0, 50);
    m_spotsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_spotsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_spotsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_spotsTable->setAlternatingRowColors(true);
    m_spotsTable->verticalHeader()->setVisible(false);

    spotsLayout->addWidget(m_spotsTable);

    // Spots Bottom Bar
    QHBoxLayout* spotsBottomBar = new QHBoxLayout();
    m_spotsCountLabel = new QLabel("0 feeding spots");
    m_spotsCountLabel->setStyleSheet("color: #718096; font-size: 13px;");
    spotsBottomBar->addWidget(m_spotsCountLabel);
    spotsBottomBar->addStretch();
    spotsLayout->addLayout(spotsBottomBar);

    m_tabWidget->addTab(spotsTab, "📍 Feeding Spots");

    // ===== Feeding Logs Tab =====
    QWidget* logsTab = new QWidget();
    QVBoxLayout* logsLayout = new QVBoxLayout(logsTab);
    logsLayout->setSpacing(15);

    // Logs Top Bar
    QHBoxLayout* logsTopBar = new QHBoxLayout();
    logsTopBar->addStretch();
    m_refreshLogsBtn = new QPushButton("🔄 Refresh");
    logsTopBar->addWidget(m_refreshLogsBtn);
    logsLayout->addLayout(logsTopBar);

    // Logs Table
    m_logsTable = new QTableWidget();
    m_logsTable->setColumnCount(6);
    m_logsTable->setHorizontalHeaderLabels({
        "ID", "Spot", "Feeding Time", "Food Type", "Water", "Notes"
    });
    m_logsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_logsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_logsTable->setColumnWidth(0, 50);
    m_logsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_logsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_logsTable->setAlternatingRowColors(true);
    m_logsTable->verticalHeader()->setVisible(false);

    logsLayout->addWidget(m_logsTable);

    // Logs Bottom Bar
    QHBoxLayout* logsBottomBar = new QHBoxLayout();
    m_logsCountLabel = new QLabel("0 feeding logs");
    m_logsCountLabel->setStyleSheet("color: #718096; font-size: 13px;");
    logsBottomBar->addWidget(m_logsCountLabel);
    logsBottomBar->addStretch();
    logsLayout->addLayout(logsBottomBar);

    m_tabWidget->addTab(logsTab, "📋 Feeding History");

    mainLayout->addWidget(m_tabWidget);
}

void FeedingWidget::setupStyles()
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

        QPushButton {
            padding: 10px 20px;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        #addSpotBtn {
            background-color: #667eea;
            color: white;
        }
        #addSpotBtn:hover {
            background-color: #5a67d8;
        }

        #editSpotBtn {
            background-color: #ed8936;
            color: white;
        }
        #editSpotBtn:hover:enabled {
            background-color: #dd6b20;
        }
        #editSpotBtn:disabled {
            background-color: #cbd5e0;
        }

        #deleteSpotBtn {
            background-color: #f56565;
            color: white;
        }
        #deleteSpotBtn:hover:enabled {
            background-color: #e53e3e;
        }
        #deleteSpotBtn:disabled {
            background-color: #cbd5e0;
        }

        #quickFeedBtn {
            background-color: #48bb78;
            color: white;
        }
        #quickFeedBtn:hover:enabled {
            background-color: #38a169;
        }
        #quickFeedBtn:disabled {
            background-color: #cbd5e0;
        }

        #logFeedingBtn {
            background-color: #38b2ac;
            color: white;
        }
        #logFeedingBtn:hover:enabled {
            background-color: #319795;
        }
        #logFeedingBtn:disabled {
            background-color: #cbd5e0;
        }

        #refreshSpotsBtn, #refreshLogsBtn {
            background-color: #4299e1;
            color: white;
            padding: 10px 12px;
            font-size: 16px;
        }
        #refreshSpotsBtn:hover, #refreshLogsBtn:hover {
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

    m_addSpotBtn->setObjectName("addSpotBtn");
    m_editSpotBtn->setObjectName("editSpotBtn");
    m_deleteSpotBtn->setObjectName("deleteSpotBtn");
    m_quickFeedBtn->setObjectName("quickFeedBtn");
    m_logFeedingBtn->setObjectName("logFeedingBtn");
    m_refreshSpotsBtn->setObjectName("refreshSpotsBtn");
    m_refreshLogsBtn->setObjectName("refreshLogsBtn");
}

void FeedingWidget::setupConnections()
{
    // Spots tab
    connect(m_addSpotBtn, &QPushButton::clicked, this, &FeedingWidget::onAddSpotClicked);
    connect(m_editSpotBtn, &QPushButton::clicked, this, &FeedingWidget::onEditSpotClicked);
    connect(m_deleteSpotBtn, &QPushButton::clicked, this, &FeedingWidget::onDeleteSpotClicked);
    connect(m_quickFeedBtn, &QPushButton::clicked, this, &FeedingWidget::onQuickFeedClicked);
    connect(m_logFeedingBtn, &QPushButton::clicked, this, &FeedingWidget::onLogFeedingClicked);
    connect(m_refreshSpotsBtn, &QPushButton::clicked, this, &FeedingWidget::refreshData);

    connect(m_spotsTable, &QTableWidget::itemSelectionChanged,
            this, &FeedingWidget::onSpotTableSelectionChanged);
    connect(m_spotsTable, &QTableWidget::cellDoubleClicked,
            this, &FeedingWidget::onSpotTableDoubleClicked);

    // Logs tab
    connect(m_refreshLogsBtn, &QPushButton::clicked, this, &FeedingWidget::loadFeedingLogs);

    // Controller
    if (m_controller) {
        connect(m_controller, &FeedingController::dataChanged,
                this, &FeedingWidget::onControllerDataChanged);
    }
}

void FeedingWidget::refreshData()
{
    loadFeedingSpots();
    loadFeedingLogs();
}

void FeedingWidget::loadFeedingSpots()
{
    if (!m_controller) return;
    m_spots = m_controller->getAllFeedingSpots();
    populateSpotsTable(m_spots);
}

void FeedingWidget::loadFeedingLogs()
{
    if (!m_controller) return;
    m_logs = m_controller->getRecentLogs(100);
    populateLogsTable(m_logs);
}

void FeedingWidget::populateSpotsTable(const QList<FeedingSpot>& spots)
{
    m_spotsTable->setRowCount(0);
    m_spotsTable->setRowCount(spots.count());

    for (int i = 0; i < spots.count(); ++i) {
        const FeedingSpot& spot = spots[i];

        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, spot.getId());
        idItem->setData(Qt::UserRole, spot.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_spotsTable->setItem(i, 0, idItem);

        m_spotsTable->setItem(i, 1, new QTableWidgetItem(spot.getName()));
        m_spotsTable->setItem(i, 2, new QTableWidgetItem(spot.getLocation()));

        QTableWidgetItem* capItem = new QTableWidgetItem(QString::number(spot.getCapacity()));
        capItem->setTextAlignment(Qt::AlignCenter);
        m_spotsTable->setItem(i, 3, capItem);

        QString lastFeeding = spot.getLastFeedingTime().isValid()
                                  ? spot.getLastFeedingTime().toString("yyyy-MM-dd hh:mm")
                                  : "Never";
        m_spotsTable->setItem(i, 4, new QTableWidgetItem(lastFeeding));

        // Status based on last feeding
        QString status = spot.getStatus();
        QColor statusColor;
        QString statusText;
        if (status == "Urgent") {
            statusText = "🔴 Urgent";
            statusColor = QColor("#f56565");
        } else if (status == "Soon") {
            statusText = "🟠 Soon";
            statusColor = QColor("#ed8936");
        } else {
            statusText = "🟢 OK";
            statusColor = QColor("#48bb78");
        }
        QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(statusColor);
        m_spotsTable->setItem(i, 5, statusItem);

        QTableWidgetItem* activeItem = new QTableWidgetItem(spot.isActive() ? "✅ Yes" : "❌ No");
        activeItem->setTextAlignment(Qt::AlignCenter);
        m_spotsTable->setItem(i, 6, activeItem);
    }

    m_spotsCountLabel->setText(QString("%1 feeding spot%2")
                                   .arg(spots.count()).arg(spots.count() != 1 ? "s" : ""));
    updateButtonStates();
}

void FeedingWidget::populateLogsTable(const QList<FeedingLog>& logs)
{
    m_logsTable->setRowCount(0);
    m_logsTable->setRowCount(logs.count());

    for (int i = 0; i < logs.count(); ++i) {
        const FeedingLog& log = logs[i];

        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, log.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_logsTable->setItem(i, 0, idItem);

        // Find spot name
        QString spotName = QString("Spot #%1").arg(log.getFeedingSpotId());
        for (const FeedingSpot& spot : m_spots) {
            if (spot.getId() == log.getFeedingSpotId()) {
                spotName = spot.getName();
                break;
            }
        }
        m_logsTable->setItem(i, 1, new QTableWidgetItem(spotName));

        m_logsTable->setItem(i, 2, new QTableWidgetItem(
                                       log.getFeedingTime().toString("yyyy-MM-dd hh:mm")));
        m_logsTable->setItem(i, 3, new QTableWidgetItem(log.getFoodType()));

        QTableWidgetItem* waterItem = new QTableWidgetItem(
            log.isWaterProvided() ? "✅ Yes" : "❌ No");
        waterItem->setTextAlignment(Qt::AlignCenter);
        m_logsTable->setItem(i, 4, waterItem);

        m_logsTable->setItem(i, 5, new QTableWidgetItem(log.getNotes()));
    }

    m_logsCountLabel->setText(QString("%1 feeding log%2")
                                  .arg(logs.count()).arg(logs.count() != 1 ? "s" : ""));
}

void FeedingWidget::updateButtonStates()
{
    bool hasSelection = m_spotsTable->currentRow() >= 0;
    m_editSpotBtn->setEnabled(hasSelection);
    m_deleteSpotBtn->setEnabled(hasSelection);
    m_quickFeedBtn->setEnabled(hasSelection);
    m_logFeedingBtn->setEnabled(hasSelection);
}

void FeedingWidget::onSpotTableSelectionChanged()
{
    updateButtonStates();
}

int FeedingWidget::getSelectedSpotId()
{
    int row = m_spotsTable->currentRow();
    if (row < 0) return -1;

    QTableWidgetItem* item = m_spotsTable->item(row, 0);
    if (!item) return -1;

    return item->data(Qt::UserRole).toInt();
}

void FeedingWidget::onAddSpotClicked()
{
    showSpotDialog(nullptr);
}

void FeedingWidget::onEditSpotClicked()
{
    int spotId = getSelectedSpotId();
    if (spotId < 0) return;

    auto spot = m_controller->getFeedingSpotById(spotId);
    if (spot.has_value()) {
        FeedingSpot s = spot.value();
        showSpotDialog(&s);
    }
}

void FeedingWidget::onDeleteSpotClicked()
{
    int spotId = getSelectedSpotId();
    if (spotId < 0) return;

    QString spotName = m_spotsTable->item(m_spotsTable->currentRow(), 1)->text();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Delete Feeding Spot");
    msgBox.setText(QString("Are you sure you want to delete '%1'?").arg(spotName));
    msgBox.setInformativeText("This will also delete all feeding logs for this spot.");
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);

    if (msgBox.exec() == QMessageBox::Yes) {
        if (m_controller->removeFeedingSpot(spotId)) {
            QMessageBox::information(this, "Success", "Feeding spot deleted.");
        } else {
            QMessageBox::critical(this, "Error", "Failed to delete feeding spot.");
        }
    }
}

void FeedingWidget::onQuickFeedClicked()
{
    int spotId = getSelectedSpotId();
    if (spotId < 0) return;

    QString spotName = m_spotsTable->item(m_spotsTable->currentRow(), 1)->text();

    bool ok;
    QString notes = QInputDialog::getText(this, "Quick Feed",
                                          QString("Log feeding at '%1':").arg(spotName),
                                          QLineEdit::Normal, "", &ok);

    if (ok) {
        int logId = m_controller->quickFeed(spotId, m_currentUserId, notes);
        if (logId > 0) {
            QMessageBox::information(this, "Success", "Feeding logged successfully!");
        } else {
            QMessageBox::critical(this, "Error", "Failed to log feeding.");
        }
    }
}

void FeedingWidget::onLogFeedingClicked()
{
    int spotId = getSelectedSpotId();
    if (spotId < 0) return;

    showFeedingLogDialog(spotId);
}

void FeedingWidget::onSpotTableDoubleClicked(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
    onEditSpotClicked();
}

void FeedingWidget::onControllerDataChanged()
{
    loadFeedingSpots();
    loadFeedingLogs();
}

void FeedingWidget::showSpotDialog(FeedingSpot* spot)
{
    FeedingSpotDialog dialog(m_controller, spot, this);
    dialog.setCurrentUserId(m_currentUserId);
    dialog.exec();
}

void FeedingWidget::showFeedingLogDialog(int spotId)
{
    // Simplified - use quick feed for now
    onQuickFeedClicked();
}
