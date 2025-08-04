#include "iot_device.h"
#include "ui_iot_device.h"

iot_device::iot_device(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::iot_device)
{
    ui->setupUi(this);
}

iot_device::~iot_device()
{
    delete ui;
}
