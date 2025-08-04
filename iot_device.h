#ifndef IOT_DEVICE_H
#define IOT_DEVICE_H

#include <QWidget>

namespace Ui {
class iot_device;
}

class iot_device : public QWidget
{
    Q_OBJECT

public:
    explicit iot_device(QWidget *parent = nullptr);
    ~iot_device();

private:
    Ui::iot_device *ui;
};

#endif // IOT_DEVICE_H
