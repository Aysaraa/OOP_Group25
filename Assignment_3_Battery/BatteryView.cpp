#include "BatteryView.h"

#include <QPainter>
#include <QLinearGradient>
#include <QFont>

// BatteryView is a View class that use the Battery and BatteryPack.


// V variable must be larger than 0 but smaller than 1.
static double calculateVoltValue(double v)
{
    if (v < 0.0) return 0.0;
    if (v > 1.0) return 1.0;
    return v;
}

// That function return the Color value according to the current Capacity
// Empty = Red
// Filled = Green
static QColor chargeColor(double currentCapacity)
{
    if (currentCapacity < 0.25) return QColor(200, 60, 60);
    if (currentCapacity < 0.60) return QColor(230, 170, 40);
    return QColor(80, 170, 90);
}

BatteryView::BatteryView(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(520, 360);
}

// Set Pack function is must function.
void BatteryView::setPack(BatteryPack *p)
{
    pack = p;
    update();
}

void BatteryView::setCells(const std::vector<Battery*>& list)
{
    cells = list;
    update();
}

// This type is for parallel or series.
void BatteryView::setType(BatteryPack::ConnectionType t)
{
    type = t;
    update();
}

// sizeHint function uses for the ScrollView on the BatteryPack.
// The screen window should not extend but the scroll bar coming on the window.
QSize BatteryView::sizeHint() const
{
    // Each battery declared with the Card variable.
    // Each card have a width and height sizes.
    const int headerH = 70;
    // Between two battery have a gap for the UI.
    const int gap = 14;
    const int cardH = 110;
    const int cardW = 200;

    int n = static_cast<int>(cells.size());
    if (n < 1) n = 1;

    // Differences for the Pack type
    // Gap will be different.
    // Series = Height is a small
    // Parallel = Width is a small.
    if (type == BatteryPack::SERIES) {
        int h = headerH + n * cardH + (n - 1) * gap + 30;
        int w = 560;
        return QSize(w, h);
    } else {
        int w = n * cardW + (n - 1) * gap + 40;
        int h = 420;
        return QSize(w, h);
    }
}

QSize BatteryView::minimumSizeHint() const
{
    return sizeHint();
}

// Paint event will be update the UI.
void BatteryView::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    // Painter is the main variable on the Qt when editing the UI.
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(245, 246, 248));

    // Same values on the battery.
    const int headerH = 70;
    QRect header = QRect(18, 10, width() - 36, headerH - 20);
    QRect content = QRect(18, headerH, width() - 36, height() - headerH - 18);


    // Drawing selection.
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10, QFont::Bold));

    if (!pack) {
        painter.drawText(rect(), Qt::AlignCenter, "No BatteryPack");
        return;
    }

    // Printing the information.
    painter.drawText(header, Qt::AlignLeft | Qt::AlignTop,
                     QString("Voltage: %1 V   Capacity: %2 mAh   Charge: %3 mAh")
                         .arg(pack->getVoltage())
                         .arg(pack->getCapacity())
                         .arg(pack->getCharge())
                     );

    if (cells.empty()) {
        painter.setFont(QFont("Arial", 10));
        painter.drawText(content, Qt::AlignCenter, "Empty Pack");
        return;
    }

    int n = static_cast<int>(cells.size());
    int spacing = 14;

    // Each cell Rectangle declared the battery.
    auto cellRect = [&](int i) -> QRect {
        // Control the pack type.
        // Each type have different printing choice.
        if (type == BatteryPack::SERIES) {
            // Series Battery = Vertical Statement
            int h = (content.height() - spacing * (n - 1)) / n;
            if (h < 110) h = 110;
            // Ading the y value with the battery size.
            int y = content.y() + i * (h + spacing);
            return QRect(content.x(), y, content.width(), h);
        } else {
            //  Parallel = Horizantal
            int w = (content.width() - spacing * (n - 1)) / n;
            if (w < 200) w = 200;
            // Adding x to the battery size.
            int x = content.x() + i * (w + spacing);
            return QRect(x, content.y(), w, content.height());
        }
    };

    // Each battery drawing on the screen with the proper X, Y values.
    for (int i = 0; i < n; ++i) {
        Battery* b = cells[i];

        double pct = 0.0;
        if (b->getCapacity() > 0) {
            pct = calculateVoltValue(b->getCharge() / b->getCapacity());
        }

        QRect r = cellRect(i);

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(255, 255, 255));
        painter.drawRoundedRect(r, 12, 12);

        QRect inner = r.adjusted(12, 12, -12, -12);

        QRect bar = inner;
        if (type == BatteryPack::SERIES) {
            int h = static_cast<int>(inner.height() * pct);
            bar.setTop(inner.bottom() - h);
        } else {
            int w = static_cast<int>(inner.width() * pct);
            bar.setWidth(w);
        }

        QLinearGradient grad(bar.topLeft(), bar.bottomRight());
        QColor base = chargeColor(pct);
        grad.setColorAt(0.0, base.lighter(125));
        grad.setColorAt(1.0, base.darker(120));

        painter.setBrush(grad);
        painter.drawRoundedRect(bar, 8, 8);

        painter.setPen(Qt::black);
        painter.setFont(QFont("Arial", 9));

        QString info =
            QString("Cell %1\n%2 V\n%3 / %4 mAh\n%5%")
                .arg(i + 1)
                .arg(b->getVoltage())
                .arg(b->getCharge())
                .arg(b->getCapacity())
                .arg(static_cast<int>(pct * 100));

        painter.drawText(inner, Qt::AlignLeft | Qt::AlignTop, info);
    }
}
