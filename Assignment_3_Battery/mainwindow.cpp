#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->radioSeries->setChecked(true);
    currentType = BatteryPack::SERIES;

    updateUI();
}

MainWindow::~MainWindow()
{
    for (Battery* b : batteriesInPack) delete b;
    batteriesInPack.clear();

    delete pack;
    delete ui;
}

// In the battery diagram have a Scroll Area.
// Because the window extend with the battery amount, The solution is the Scroll Area.
void MainWindow::updateUI()
{
    auto sa = findChild<QScrollArea*>("scrollArea");

    if (!pack) {
        ui->labelTotalVoltage->setText("0");
        ui->labelTotalCapacity->setText("0");
        ui->labelTotalCharge->setText("0");

        ui->batteryView->setPack(nullptr);
        ui->batteryView->setCells({});
        ui->batteryView->setType(currentType);

        ui->batteryView->setMinimumSize(ui->batteryView->sizeHint());
        ui->batteryView->updateGeometry();

        if (sa) {
            sa->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
            sa->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
        return;
    }

    ui->labelTotalVoltage->setText(QString::number(pack->getVoltage()));
    ui->labelTotalCapacity->setText(QString::number(pack->getCapacity()));
    ui->labelTotalCharge->setText(QString::number(pack->getCharge()));

    ui->batteryView->setPack(pack);
    ui->batteryView->setType(currentType);
    ui->batteryView->setCells(batteriesInPack);

    ui->batteryView->setMinimumSize(ui->batteryView->sizeHint());
    ui->batteryView->updateGeometry();

    if (sa) {
        if (currentType == BatteryPack::SERIES) {
            sa->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
            sa->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        } else {
            sa->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            sa->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
    }
}

// Create Pack Button will update the UI.
// Selection of the Pack is necesarry.
void MainWindow::on_btnCreatePack_clicked()
{
    // Select the one choice on the radio button.
    currentType = ui->radioSeries->isChecked()
    ? BatteryPack::SERIES
    : BatteryPack::PARALLEL;

    delete pack;
    pack = new BatteryPack(currentType);

    for (Battery* b : batteriesInPack) {
        pack->add(b);
    }

    updateUI();
}

// Add batterty button.
// Add a new battery to the pack.
void MainWindow::on_btnAddBattery_clicked()
{
    // Check the pack is exist or not.
    if (!pack) {
        QMessageBox::warning(this, "No Pack", "Create a BatteryPack first.");
        return;
    }

    // okV is a flag variagle for the Volt, capacity etc
    bool okV = false, okC = false, okCh = false;

    // Take the variable values from the UI.
    double v  = ui->lineVoltage->text().toDouble(&okV);
    double c  = ui->lineCapacity->text().toDouble(&okC);
    double ch = ui->lineInitialCharge->text().toDouble(&okCh);

    // Check the capacity.
    if (!okV || !okC || !okCh || c <= 0) {
        QMessageBox::warning(this, "Invalid Input",
                             "Enter valid input values.\nCapacity must be > 0.");
        return;
    }

    if (ch < 0) ch = 0;
    if (ch > c) ch = c;

    Battery* b = new Battery(v, c, ch);
    batteriesInPack.push_back(b);
    pack->add(b);

    updateUI();
}

// Use button function.
void MainWindow::on_btnUse_clicked()
{
    // Control the pack selection.
    if (!pack) return;

    bool ok = false;
    double hours = ui->lineHours->text().toDouble(&ok);
    // Check the hours input text area is empty or not.
    if (!ok || hours < 0) {
        QMessageBox::warning(this, "Invalid Input", "Hours must be > 0.");
        return;
    }

    pack->use(hours);
    updateUI();
}

// Recharge button state function.
// Each recharge event will update the UI.
void MainWindow::on_btnRecharge_clicked()
{
    // If there is no pack don't running.
    if (!pack) return;
    // Ok is the flag variable on this function.
    bool ok = false;
    double hours = ui->lineHours->text().toDouble(&ok);
    if (!ok || hours < 0) {
        QMessageBox::warning(this, "Invalid Input", "Hours must be > 0.");
        return;
    }

    pack->recharge(hours);
    updateUI();
}
