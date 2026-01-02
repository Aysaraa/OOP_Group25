#include "animalswidget.h"
#include "animalcontroller.h"
#include "animaldialog.h"
#include "notificationservice.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDebug>
#include <QFile>
#include <QPixmap>

AnimalsWidget::AnimalsWidget(AnimalController* controller, QWidget *parent)
    : QWidget(parent)
    , m_controller(controller)
    , m_currentUserId(-1)
{
    setupUI();
    setupStyles();
    setupConnections();
}

void AnimalsWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    QHBoxLayout* searchBar = new QHBoxLayout();
    searchBar->setSpacing(12);

    m_searchInput = new QLineEdit();
    m_searchInput->setPlaceholderText("Search by name, breed, location...");
    m_searchInput->setMinimumWidth(300);
    m_searchInput->setFixedHeight(42);
    m_searchInput->setClearButtonEnabled(true);

    m_speciesFilter = new QComboBox();
    m_speciesFilter->addItem("All Species", -1);
    m_speciesFilter->addItem("Cats", 1);
    m_speciesFilter->addItem("Dogs", 2);
    m_speciesFilter->setFixedHeight(42);
    m_speciesFilter->setMinimumWidth(140);

    m_statusFilter = new QComboBox();
    m_statusFilter->addItem("All Status", "");
    m_statusFilter->addItem("Needs Medical Check", "needs_medical_check");
    m_statusFilter->addItem("Under Treatment", "under_treatment");
    m_statusFilter->addItem("Healthy", "healthy");
    m_statusFilter->addItem("Neutered", "neutered");
    m_statusFilter->addItem("Adopted", "adopted");
    m_statusFilter->setFixedHeight(42);
    m_statusFilter->setMinimumWidth(160);

    searchBar->addWidget(m_searchInput, 1);
    searchBar->addWidget(m_speciesFilter);
    searchBar->addWidget(m_statusFilter);
    searchBar->addStretch();

    mainLayout->addLayout(searchBar);

    QHBoxLayout* actionBar = new QHBoxLayout();
    actionBar->setSpacing(10);

    m_addBtn = new QPushButton("Add Animal");
    m_addBtn->setFixedHeight(40);
    m_addBtn->setMinimumWidth(120);

    m_viewBtn = new QPushButton("View");
    m_viewBtn->setFixedHeight(40);
    m_viewBtn->setMinimumWidth(80);

    m_editBtn = new QPushButton("Edit");
    m_editBtn->setFixedHeight(40);
    m_editBtn->setMinimumWidth(80);

    m_deleteBtn = new QPushButton("Delete");
    m_deleteBtn->setFixedHeight(40);
    m_deleteBtn->setMinimumWidth(80);

    m_refreshBtn = new QPushButton("Refresh");
    m_refreshBtn->setFixedHeight(40);
    m_refreshBtn->setMinimumWidth(90);

    m_viewBtn->setEnabled(false);
    m_editBtn->setEnabled(false);
    m_deleteBtn->setEnabled(false);

    actionBar->addWidget(m_addBtn);
    actionBar->addWidget(m_viewBtn);
    actionBar->addWidget(m_editBtn);
    actionBar->addWidget(m_deleteBtn);
    actionBar->addStretch();
    actionBar->addWidget(m_refreshBtn);

    mainLayout->addLayout(actionBar);

    m_table = new QTableWidget();
    m_table->setColumnCount(10);
    m_table->setHorizontalHeaderLabels({
        "ID", "Photo", "Name", "Species", "Breed", "Gender", "Age", "Status", "Location", "Adoptable"
    });

    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 50);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    m_table->setColumnWidth(1, 60);
    m_table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    m_table->setColumnWidth(5, 80);
    m_table->horizontalHeader()->setSectionResizeMode(9, QHeaderView::Fixed);
    m_table->setColumnWidth(9, 90);

    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSortingEnabled(true);
    m_table->setIconSize(QSize(45, 45));

    mainLayout->addWidget(m_table);

    QHBoxLayout* bottomBar = new QHBoxLayout();
    m_countLabel = new QLabel("0 animals");
    m_countLabel->setStyleSheet("color: #718096; font-size: 13px;");
    bottomBar->addWidget(m_countLabel);
    bottomBar->addStretch();

    mainLayout->addLayout(bottomBar);
}

void AnimalsWidget::setupStyles()
{
    QString style = R"(
        QLineEdit {
            padding: 10px 15px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 14px;
            background-color: white;
        }
        QLineEdit:focus {
            border-color: #667eea;
        }

        QComboBox {
            padding: 10px 15px;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            font-size: 14px;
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
            padding: 10px 20px;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        #addBtn {
            background-color: #667eea;
            color: white;
        }
        #addBtn:hover {
            background-color: #5a67d8;
        }

        #viewBtn {
            background-color: #38b2ac;
            color: white;
        }
        #viewBtn:hover:enabled {
            background-color: #319795;
        }
        #viewBtn:disabled {
            background-color: #cbd5e0;
            color: #a0aec0;
        }

        #editBtn {
            background-color: #ed8936;
            color: white;
        }
        #editBtn:hover:enabled {
            background-color: #dd6b20;
        }
        #editBtn:disabled {
            background-color: #cbd5e0;
            color: #a0aec0;
        }

        #deleteBtn {
            background-color: #f56565;
            color: white;
        }
        #deleteBtn:hover:enabled {
            background-color: #e53e3e;
        }
        #deleteBtn:disabled {
            background-color: #cbd5e0;
            color: #a0aec0;
        }

        #refreshBtn {
            background-color: #4299e1;
            color: white;
            padding: 10px 12px;
            font-size: 14px;
        }
        #refreshBtn:hover {
            background-color: #3182ce;
        }

        QTableWidget {
            background-color: white;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            gridline-color: #edf2f7;
            font-size: 13px;
        }
        QTableWidget::item {
            padding: 8px;
            border-bottom: 1px solid #edf2f7;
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
            padding: 12px 8px;
            border: none;
            border-bottom: 2px solid #e2e8f0;
            font-weight: bold;
            color: #4a5568;
            font-size: 13px;
        }
    )";

    setStyleSheet(style);

    m_addBtn->setObjectName("addBtn");
    m_viewBtn->setObjectName("viewBtn");
    m_editBtn->setObjectName("editBtn");
    m_deleteBtn->setObjectName("deleteBtn");
    m_refreshBtn->setObjectName("refreshBtn");
}

void AnimalsWidget::setupConnections()
{
    connect(m_addBtn, &QPushButton::clicked, this, &AnimalsWidget::onAddClicked);
    connect(m_viewBtn, &QPushButton::clicked, this, &AnimalsWidget::onViewClicked);
    connect(m_editBtn, &QPushButton::clicked, this, &AnimalsWidget::onEditClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &AnimalsWidget::onDeleteClicked);
    connect(m_refreshBtn, &QPushButton::clicked, this, &AnimalsWidget::refreshData);

    connect(m_searchInput, &QLineEdit::textChanged, this, &AnimalsWidget::onSearchTextChanged);
    connect(m_speciesFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AnimalsWidget::onFilterChanged);
    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AnimalsWidget::onFilterChanged);

    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &AnimalsWidget::onTableSelectionChanged);
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, &AnimalsWidget::onTableDoubleClicked);

    if (m_controller) {
        connect(m_controller, &AnimalController::dataChanged,
                this, &AnimalsWidget::onControllerDataChanged);
    }
}

void AnimalsWidget::refreshData()
{
    loadAnimals();
}

void AnimalsWidget::loadAnimals()
{
    if (!m_controller) {
        qWarning() << "[AnimalsWidget] No controller set!";
        return;
    }

    m_animals = m_controller->getAllAnimals();
    applyFilters();
}

void AnimalsWidget::applyFilters()
{
    m_filteredAnimals = m_animals;

    int speciesId = m_speciesFilter->currentData().toInt();
    if (speciesId > 0) {
        QList<Animal> temp;
        for (const Animal& a : m_filteredAnimals) {
            if (a.getSpeciesId() == speciesId) {
                temp.append(a);
            }
        }
        m_filteredAnimals = temp;
    }

    QString status = m_statusFilter->currentData().toString();
    if (!status.isEmpty()) {
        QList<Animal> temp;
        for (const Animal& a : m_filteredAnimals) {
            if (Animal::statusToString(a.getStatus()) == status) {
                temp.append(a);
            }
        }
        m_filteredAnimals = temp;
    }

    QString search = m_searchInput->text().trimmed().toLower();
    if (!search.isEmpty()) {
        QList<Animal> temp;
        for (const Animal& a : m_filteredAnimals) {
            if (a.getName().toLower().contains(search) ||
                a.getBreed().toLower().contains(search) ||
                a.getLocation().toLower().contains(search) ||
                a.getColor().toLower().contains(search)) {
                temp.append(a);
            }
        }
        m_filteredAnimals = temp;
    }

    populateTable(m_filteredAnimals);
}

void AnimalsWidget::onSearchTextChanged(const QString& text)
{
    Q_UNUSED(text);
    applyFilters();
}

void AnimalsWidget::onFilterChanged()
{
    applyFilters();
}

void AnimalsWidget::populateTable(const QList<Animal>& animals)
{
    m_table->setSortingEnabled(false);
    m_table->setRowCount(0);
    m_table->setRowCount(animals.count());

    for (int i = 0; i < animals.count(); ++i) {
        const Animal& animal = animals[i];
        m_table->setRowHeight(i, 55);

        // ID (column 0)
        QTableWidgetItem* idItem = new QTableWidgetItem();
        idItem->setData(Qt::DisplayRole, animal.getId());
        idItem->setData(Qt::UserRole, animal.getId());
        idItem->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(i, 0, idItem);

        // Photo (column 1)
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
        m_table->setItem(i, 1, photoItem);

        // Name (column 2)
        m_table->setItem(i, 2, new QTableWidgetItem(animal.getName()));

        // Species (column 3)
        QString speciesText = animal.getSpeciesId() == 1 ? "Cat" : "Dog";
        m_table->setItem(i, 3, new QTableWidgetItem(speciesText));

        // Breed (column 4)
        m_table->setItem(i, 4, new QTableWidgetItem(animal.getBreed()));

        // Gender (column 5)
        QTableWidgetItem* genderItem = new QTableWidgetItem(animal.getGender());
        genderItem->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(i, 5, genderItem);

        // Age (column 6)
        m_table->setItem(i, 6, new QTableWidgetItem(animal.getAgeEstimate()));

        // Status (column 7)
        QString statusText;
        QColor statusColor;
        switch (animal.getStatus()) {
        case Animal::Status::NeedsMedicalCheck:
            statusText = "Needs Check";
            statusColor = QColor("#f56565");
            break;
        case Animal::Status::UnderTreatment:
            statusText = "Treatment";
            statusColor = QColor("#ed8936");
            break;
        case Animal::Status::Healthy:
            statusText = "Healthy";
            statusColor = QColor("#48bb78");
            break;
        case Animal::Status::Neutered:
            statusText = "Neutered";
            statusColor = QColor("#4299e1");
            break;
        case Animal::Status::Adopted:
            statusText = "Adopted";
            statusColor = QColor("#9f7aea");
            break;
        case Animal::Status::Deceased:
            statusText = "Deceased";
            statusColor = QColor("#718096");
            break;
        }
        QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(statusColor);
        m_table->setItem(i, 7, statusItem);

        // Location (column 8)
        m_table->setItem(i, 8, new QTableWidgetItem(animal.getLocation()));

        // Adoptable (column 9)
        QTableWidgetItem* adoptableItem = new QTableWidgetItem(
            animal.isAdoptable() ? "Yes" : "No"
            );
        adoptableItem->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(i, 9, adoptableItem);
    }

    m_table->setSortingEnabled(true);
    m_countLabel->setText(QString("%1 animal%2").arg(animals.count()).arg(animals.count() != 1 ? "s" : ""));
    updateButtonStates();
}

void AnimalsWidget::updateButtonStates()
{
    bool hasSelection = m_table->currentRow() >= 0;
    m_viewBtn->setEnabled(hasSelection);
    m_editBtn->setEnabled(hasSelection);
    m_deleteBtn->setEnabled(hasSelection);
}

void AnimalsWidget::onTableSelectionChanged()
{
    updateButtonStates();
}

int AnimalsWidget::getSelectedAnimalId()
{
    int row = m_table->currentRow();
    if (row < 0) return -1;

    QTableWidgetItem* item = m_table->item(row, 0);
    if (!item) return -1;

    return item->data(Qt::UserRole).toInt();
}

void AnimalsWidget::onAddClicked()
{
    AnimalDialog dialog(m_controller, nullptr, this);
    dialog.setCurrentUserId(m_currentUserId);

    if (dialog.exec() == QDialog::Accepted) {
        QString animalName = dialog.getAnimalName();

        if (!animalName.isEmpty()) {
            NotificationService::instance().notifyAnimalRegistered(m_currentUserId, animalName);
        }

        refreshData();
    }
}

void AnimalsWidget::onViewClicked()
{
    int animalId = getSelectedAnimalId();
    if (animalId < 0) return;

    auto animal = m_controller->getAnimalById(animalId);
    if (animal.has_value()) {
        Animal a = animal.value();
        showAnimalDialog(&a);
    }
}

void AnimalsWidget::onEditClicked()
{
    int animalId = getSelectedAnimalId();
    if (animalId < 0) return;

    auto animal = m_controller->getAnimalById(animalId);
    if (animal.has_value()) {
        Animal a = animal.value();
        showAnimalDialog(&a);
    }
}

void AnimalsWidget::onDeleteClicked()
{
    int animalId = getSelectedAnimalId();
    if (animalId < 0) return;

    int row = m_table->currentRow();
    QString animalName = m_table->item(row, 2)->text();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Delete Animal");
    msgBox.setText(QString("Are you sure you want to delete '%1'?").arg(animalName));
    msgBox.setInformativeText("This action cannot be undone.");
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);
    msgBox.setStyleSheet(R"(
        QMessageBox { background-color: white; }
        QMessageBox QLabel { color: #2d3748; font-size: 14px; }
        QPushButton {
            padding: 8px 20px; border-radius: 6px; font-size: 13px; min-width: 80px;
        }
    )");

    if (msgBox.exec() == QMessageBox::Yes) {
        if (m_controller->removeAnimal(animalId)) {
            QMessageBox::information(this, "Success", "Animal deleted successfully.");
        } else {
            QMessageBox::critical(this, "Error", "Failed to delete animal.");
        }
    }
}

void AnimalsWidget::onTableDoubleClicked(int row, int column)
{
    Q_UNUSED(row);

    if (column == 1) {
        int animalId = getSelectedAnimalId();
        if (animalId < 0) return;

        auto animal = m_controller->getAnimalById(animalId);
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
        onEditClicked();
    }
}

void AnimalsWidget::onControllerDataChanged()
{
    loadAnimals();
}

void AnimalsWidget::showAnimalDialog(Animal* animal)
{
    AnimalDialog dialog(m_controller, animal, this);
    dialog.setCurrentUserId(m_currentUserId);
    dialog.exec();
}
