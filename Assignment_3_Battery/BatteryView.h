#ifndef BATTERYVIEW_H
#define BATTERYVIEW_H

#include <QWidget>
#include <vector>

#include "Battery.h"
#include "BatteryPack.h"

class BatteryView : public QWidget
{
    Q_OBJECT
public:
    explicit BatteryView(QWidget *parent = nullptr);

    void setPack(BatteryPack* p);
    void setCells(const std::vector<Battery*>& list);
    void setType(BatteryPack::ConnectionType t);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    BatteryPack* pack = nullptr;
    std::vector<Battery*> cells;
    BatteryPack::ConnectionType type = BatteryPack::SERIES;
};

#endif // BATTERYVIEW_H
