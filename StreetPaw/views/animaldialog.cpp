#include "animaldialog.h"
#include "animalcontroller.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollArea>
#include <QFileDialog>
#include <QPixmap>
#include <QStandardPaths>
#include <QDir>
#include <QUuid>
#include <QFileInfo>
#include <QCoreApplication>
#include <QDebug>

AnimalDialog::AnimalDialog(AnimalController* controller, Animal* animal, QWidget *parent)
    : QDialog(parent)
    , m_controller(controller)
    , m_animal(animal)
    , m_isEditMode(animal != nullptr)
    , m_currentUserId(-1)
{
    setupUI();
    setupStyles();

    if (m_isEditMode) {
        setWindowTitle("Edit Animal");
        loadAnimalData();
    } else {
        setWindowTitle("Add New Animal");
    }
}

void AnimalDialog::setupUI()
{
    setFixedSize(520, 750);
    setModal(true);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(25, 20, 25, 20);

    // ===== Title =====
    QLabel* titleLabel = new QLabel(m_isEditMode ? "Edit Animal" : "Add New Animal");
    titleLabel->setObjectName("dialogTitle");
    mainLayout->addWidget(titleLabel);

    // ===== Scroll Area =====
    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QWidget* scrollContent = new QWidget();
    QVBoxLayout* scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setSpacing(15);
    scrollLayout->setContentsMargins(0, 0, 10, 0);

    // ===== Photo Group =====
    QGroupBox* photoGroup = new QGroupBox("Photo");
    QHBoxLayout* photoLayout = new QHBoxLayout(photoGroup);
    photoLayout->setContentsMargins(15, 20, 15, 15);
    photoLayout->setSpacing(15);

    m_photoLabel = new QLabel();
    m_photoLabel->setFixedSize(120, 120);
    m_photoLabel->setAlignment(Qt::AlignCenter);
    m_photoLabel->setText("No Photo");
    m_photoLabel->setObjectName("photoLabel");

    QVBoxLayout* photoBtnLayout = new QVBoxLayout();
    photoBtnLayout->setSpacing(8);

    m_selectPhotoBtn = new QPushButton("Select Photo");
    m_selectPhotoBtn->setObjectName("selectPhotoBtn");
    m_selectPhotoBtn->setFixedHeight(36);

    m_removePhotoBtn = new QPushButton("Remove");
    m_removePhotoBtn->setObjectName("removePhotoBtn");
    m_removePhotoBtn->setFixedHeight(36);
    m_removePhotoBtn->setEnabled(false);

    photoBtnLayout->addWidget(m_selectPhotoBtn);
    photoBtnLayout->addWidget(m_removePhotoBtn);
    photoBtnLayout->addStretch();

    photoLayout->addWidget(m_photoLabel);
    photoLayout->addLayout(photoBtnLayout);
    photoLayout->addStretch();

    scrollLayout->addWidget(photoGroup);

    // ===== Basic Info Group =====
    QGroupBox* basicGroup = new QGroupBox("Basic Information");
    QVBoxLayout* basicLayout = new QVBoxLayout(basicGroup);
    basicLayout->setSpacing(12);
    basicLayout->setContentsMargins(15, 20, 15, 15);

    // Name
    QLabel* nameLabel = new QLabel("Name *");
    nameLabel->setObjectName("fieldLabel");
    m_nameInput = new QLineEdit();
    m_nameInput->setPlaceholderText("Enter animal name");
    m_nameInput->setFixedHeight(38);
    basicLayout->addWidget(nameLabel);
    basicLayout->addWidget(m_nameInput);

    // Species & Gender Row
    QHBoxLayout* row1 = new QHBoxLayout();
    row1->setSpacing(15);

    QVBoxLayout* speciesCol = new QVBoxLayout();
    QLabel* speciesLabel = new QLabel("Species");
    speciesLabel->setObjectName("fieldLabel");
    m_speciesCombo = new QComboBox();
    m_speciesCombo->addItem("Cat", 1);
    m_speciesCombo->addItem("Dog", 2);
    m_speciesCombo->setFixedHeight(38);
    speciesCol->addWidget(speciesLabel);
    speciesCol->addWidget(m_speciesCombo);

    QVBoxLayout* genderCol = new QVBoxLayout();
    QLabel* genderLabel = new QLabel("Gender");
    genderLabel->setObjectName("fieldLabel");
    m_genderCombo = new QComboBox();
    m_genderCombo->addItem("Unknown");
    m_genderCombo->addItem("Male");
    m_genderCombo->addItem("Female");
    m_genderCombo->setFixedHeight(38);
    genderCol->addWidget(genderLabel);
    genderCol->addWidget(m_genderCombo);

    row1->addLayout(speciesCol);
    row1->addLayout(genderCol);
    basicLayout->addLayout(row1);

    // Breed & Age Row
    QHBoxLayout* row2 = new QHBoxLayout();
    row2->setSpacing(15);

    QVBoxLayout* breedCol = new QVBoxLayout();
    QLabel* breedLabel = new QLabel("Breed");
    breedLabel->setObjectName("fieldLabel");
    m_breedInput = new QLineEdit();
    m_breedInput->setPlaceholderText("e.g., Persian");
    m_breedInput->setFixedHeight(38);
    breedCol->addWidget(breedLabel);
    breedCol->addWidget(m_breedInput);

    QVBoxLayout* ageCol = new QVBoxLayout();
    QLabel* ageLabel = new QLabel("Age");
    ageLabel->setObjectName("fieldLabel");
    m_ageInput = new QLineEdit();
    m_ageInput->setPlaceholderText("e.g., 2 years");
    m_ageInput->setFixedHeight(38);
    ageCol->addWidget(ageLabel);
    ageCol->addWidget(m_ageInput);

    row2->addLayout(breedCol);
    row2->addLayout(ageCol);
    basicLayout->addLayout(row2);

    // Color
    QLabel* colorLabel = new QLabel("Color");
    colorLabel->setObjectName("fieldLabel");
    m_colorInput = new QLineEdit();
    m_colorInput->setPlaceholderText("e.g., Orange tabby");
    m_colorInput->setFixedHeight(38);
    basicLayout->addWidget(colorLabel);
    basicLayout->addWidget(m_colorInput);

    scrollLayout->addWidget(basicGroup);

    // ===== Location & Status Group =====
    QGroupBox* statusGroup = new QGroupBox("Location & Status");
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    statusLayout->setSpacing(12);
    statusLayout->setContentsMargins(15, 20, 15, 15);

    // Location
    QLabel* locationLabel = new QLabel("Location *");
    locationLabel->setObjectName("fieldLabel");
    m_locationInput = new QLineEdit();
    m_locationInput->setPlaceholderText("Where was the animal found?");
    m_locationInput->setFixedHeight(38);
    statusLayout->addWidget(locationLabel);
    statusLayout->addWidget(m_locationInput);

    // Status
    QLabel* statusLabel = new QLabel("Status");
    statusLabel->setObjectName("fieldLabel");
    m_statusCombo = new QComboBox();
    m_statusCombo->addItem("Needs Medical Check", "needs_medical_check");
    m_statusCombo->addItem("Under Treatment", "under_treatment");
    m_statusCombo->addItem("Healthy", "healthy");
    m_statusCombo->addItem("Neutered", "neutered");
    m_statusCombo->addItem("Adopted", "adopted");
    m_statusCombo->setFixedHeight(38);
    statusLayout->addWidget(statusLabel);
    statusLayout->addWidget(m_statusCombo);

    // Description
    QLabel* descLabel = new QLabel("Notes");
    descLabel->setObjectName("fieldLabel");
    m_descriptionInput = new QTextEdit();
    m_descriptionInput->setPlaceholderText("Additional notes about the animal...");
    m_descriptionInput->setFixedHeight(70);
    statusLayout->addWidget(descLabel);
    statusLayout->addWidget(m_descriptionInput);

    scrollLayout->addWidget(statusGroup);

    // ===== Options Group =====
    QGroupBox* optionsGroup = new QGroupBox("Health & Adoption");
    QHBoxLayout* optionsLayout = new QHBoxLayout(optionsGroup);
    optionsLayout->setContentsMargins(15, 15, 15, 15);
    optionsLayout->setSpacing(20);

    m_neuteredCheck = new QCheckBox("Neutered");
    m_vaccinatedCheck = new QCheckBox("Vaccinated");
    m_adoptableCheck = new QCheckBox("Adoptable");

    optionsLayout->addWidget(m_neuteredCheck);
    optionsLayout->addWidget(m_vaccinatedCheck);
    optionsLayout->addWidget(m_adoptableCheck);
    optionsLayout->addStretch();

    scrollLayout->addWidget(optionsGroup);
    scrollLayout->addStretch();

    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea, 1);

    // ===== Buttons =====
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);

    m_cancelBtn = new QPushButton("Cancel");
    m_saveBtn = new QPushButton(m_isEditMode ? "Save Changes" : "Add Animal");

    m_cancelBtn->setFixedHeight(44);
    m_cancelBtn->setMinimumWidth(100);
    m_saveBtn->setFixedHeight(44);
    m_saveBtn->setMinimumWidth(150);

    buttonLayout->addStretch();
    buttonLayout->addWidget(m_cancelBtn);
    buttonLayout->addWidget(m_saveBtn);

    mainLayout->addLayout(buttonLayout);

    // Connections
    connect(m_saveBtn, &QPushButton::clicked, this, &AnimalDialog::onSaveClicked);
    connect(m_cancelBtn, &QPushButton::clicked, this, &AnimalDialog::onCancelClicked);
    connect(m_selectPhotoBtn, &QPushButton::clicked, this, &AnimalDialog::onSelectPhotoClicked);
    connect(m_removePhotoBtn, &QPushButton::clicked, [this]() {
        m_photoPath.clear();
        m_photoLabel->clear();
        m_photoLabel->setText("No Photo");
        m_removePhotoBtn->setEnabled(false);
    });
}

void AnimalDialog::setupStyles()
{
    QString style = R"(
        QDialog {
            background-color: #f7fafc;
        }

        #dialogTitle {
            font-size: 22px;
            font-weight: bold;
            color: #2d3748;
            padding-bottom: 5px;
        }

        #fieldLabel {
            font-size: 13px;
            font-weight: 600;
            color: #4a5568;
            margin-bottom: 2px;
        }

        #photoLabel {
            background-color: #edf2f7;
            border: 2px dashed #cbd5e0;
            border-radius: 10px;
            color: #a0aec0;
            font-size: 12px;
        }

        #selectPhotoBtn {
            background-color: #4299e1;
            color: white;
            border: none;
            border-radius: 6px;
            font-weight: bold;
            padding: 8px 15px;
        }
        #selectPhotoBtn:hover {
            background-color: #3182ce;
        }

        #removePhotoBtn {
            background-color: #e2e8f0;
            color: #4a5568;
            border: none;
            border-radius: 6px;
            font-weight: bold;
            padding: 8px 15px;
        }
        #removePhotoBtn:hover:enabled {
            background-color: #cbd5e0;
        }
        #removePhotoBtn:disabled {
            background-color: #edf2f7;
            color: #a0aec0;
        }

        QGroupBox {
            font-weight: bold;
            font-size: 14px;
            color: #2d3748;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            margin-top: 12px;
            padding-top: 8px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
            background-color: white;
        }

        QLineEdit {
            padding: 8px 12px;
            border: 1px solid #e2e8f0;
            border-radius: 6px;
            font-size: 14px;
            background-color: #fafafa;
            color: #2d3748;
        }
        QLineEdit:focus {
            border: 2px solid #667eea;
            background-color: white;
        }

        QComboBox {
            padding: 8px 12px;
            border: 1px solid #e2e8f0;
            border-radius: 6px;
            font-size: 14px;
            background-color: #fafafa;
            color: #2d3748;
        }
        QComboBox:focus {
            border: 2px solid #667eea;
            background-color: white;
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

        QTextEdit {
            padding: 8px;
            border: 1px solid #e2e8f0;
            border-radius: 6px;
            font-size: 14px;
            background-color: #fafafa;
            color: #2d3748;
        }
        QTextEdit:focus {
            border: 2px solid #667eea;
            background-color: white;
        }

        QCheckBox {
            font-size: 13px;
            spacing: 6px;
            color: #4a5568;
        }
        QCheckBox::indicator {
            width: 18px;
            height: 18px;
            border-radius: 4px;
            border: 2px solid #cbd5e0;
            background-color: white;
        }
        QCheckBox::indicator:checked {
            background-color: #667eea;
            border-color: #667eea;
        }

        QScrollArea {
            background-color: transparent;
        }
        QScrollArea > QWidget > QWidget {
            background-color: transparent;
        }

        QPushButton#saveBtn {
            background-color: #667eea;
            color: white;
            font-weight: bold;
            font-size: 14px;
            border: none;
            border-radius: 8px;
        }
        QPushButton#saveBtn:hover {
            background-color: #5a67d8;
        }

        QPushButton#cancelBtn {
            background-color: #e2e8f0;
            color: #4a5568;
            font-weight: bold;
            font-size: 14px;
            border: none;
            border-radius: 8px;
        }
        QPushButton#cancelBtn:hover {
            background-color: #cbd5e0;
        }
    )";

    setStyleSheet(style);
    m_saveBtn->setObjectName("saveBtn");
    m_cancelBtn->setObjectName("cancelBtn");
}

void AnimalDialog::onSelectPhotoClicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Select Animal Photo",
        QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
        "Images (*.png *.jpg *.jpeg *.bmp *.gif)"
        );

    if (fileName.isEmpty()) return;

    // Create photos directory
    QString photosDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/photos";
    QDir().mkpath(photosDir);

    // Generate unique filename
    QString extension = QFileInfo(fileName).suffix().toLower();
    QString newFileName = QString("animal_%1.%2")
                              .arg(QUuid::createUuid().toString(QUuid::WithoutBraces).left(8))
                              .arg(extension);
    QString destPath = photosDir + "/" + newFileName;

    // Copy file
    if (QFile::exists(destPath)) {
        QFile::remove(destPath);
    }

    if (QFile::copy(fileName, destPath)) {
        m_photoPath = destPath;

        // Show thumbnail
        QPixmap pixmap(destPath);
        if (!pixmap.isNull()) {
            m_photoLabel->setPixmap(pixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            m_removePhotoBtn->setEnabled(true);
            qDebug() << "[AnimalDialog] Photo saved:" << destPath;
        }
    } else {
        QMessageBox::warning(this, "Error", "Failed to copy photo file.");
        qWarning() << "[AnimalDialog] Failed to copy photo from" << fileName << "to" << destPath;
    }
}

void AnimalDialog::loadAnimalData()
{
    if (!m_animal) return;

    m_nameInput->setText(m_animal->getName());

    int speciesIndex = m_speciesCombo->findData(m_animal->getSpeciesId());
    if (speciesIndex >= 0) m_speciesCombo->setCurrentIndex(speciesIndex);

    m_breedInput->setText(m_animal->getBreed());
    m_ageInput->setText(m_animal->getAgeEstimate());

    int genderIndex = m_genderCombo->findText(m_animal->getGender());
    if (genderIndex >= 0) m_genderCombo->setCurrentIndex(genderIndex);

    m_colorInput->setText(m_animal->getColor());
    m_locationInput->setText(m_animal->getLocation());

    int statusIndex = m_statusCombo->findData(Animal::statusToString(m_animal->getStatus()));
    if (statusIndex >= 0) m_statusCombo->setCurrentIndex(statusIndex);

    m_descriptionInput->setText(m_animal->getDescription());

    m_neuteredCheck->setChecked(m_animal->isNeutered());
    m_vaccinatedCheck->setChecked(m_animal->isVaccinated());
    m_adoptableCheck->setChecked(m_animal->isAdoptable());

    // Load photo
    QString photoPath = m_animal->getPhoto();
    if (!photoPath.isEmpty() && QFile::exists(photoPath)) {
        m_photoPath = photoPath;
        QPixmap pixmap(photoPath);
        if (!pixmap.isNull()) {
            m_photoLabel->setPixmap(pixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            m_removePhotoBtn->setEnabled(true);
        }
    }
}

bool AnimalDialog::validateInput()
{
    QString name = m_nameInput->text().trimmed();
    QString location = m_locationInput->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Validation Error",
                             "Please enter the animal's name.");
        m_nameInput->setFocus();
        return false;
    }

    if (location.isEmpty()) {
        QMessageBox::warning(this, "Validation Error",
                             "Please enter the location where the animal was found.");
        m_locationInput->setFocus();
        return false;
    }

    return true;
}

void AnimalDialog::saveAnimal()
{
    if (!m_controller) {
        QMessageBox::critical(this, "Error", "No controller available.");
        return;
    }

    Animal animal;

    if (m_isEditMode && m_animal) {
        animal = *m_animal;
    }

    animal.setName(m_nameInput->text().trimmed());
    animal.setSpeciesId(m_speciesCombo->currentData().toInt());
    animal.setBreed(m_breedInput->text().trimmed());
    animal.setAgeEstimate(m_ageInput->text().trimmed());
    animal.setGender(m_genderCombo->currentText());
    animal.setColor(m_colorInput->text().trimmed());
    animal.setLocation(m_locationInput->text().trimmed());
    animal.setStatus(Animal::statusFromString(m_statusCombo->currentData().toString()));
    animal.setDescription(m_descriptionInput->toPlainText().trimmed());
    animal.setNeutered(m_neuteredCheck->isChecked());
    animal.setVaccinated(m_vaccinatedCheck->isChecked());
    animal.setAdoptable(m_adoptableCheck->isChecked());
    animal.setPhoto(m_photoPath);

    if (!m_isEditMode) {
        animal.setReportedBy(m_currentUserId);
    }

    bool success = false;
    if (m_isEditMode) {
        success = m_controller->updateAnimal(animal);
    } else {
        int id = m_controller->addAnimal(animal);
        success = (id > 0);
    }

    if (success) {
        accept();
    } else {
        QMessageBox::critical(this, "Error",
                              "Failed to save animal. Please try again.");
    }
}

void AnimalDialog::onSaveClicked()
{
    if (validateInput()) {
        saveAnimal();
    }
}

void AnimalDialog::onCancelClicked()
{
    reject();
}
