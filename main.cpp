#include "mainwindow.h"
#include "page_iot.h"
#include "iot_device.h"
#include "page_alert.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    iot_device d;
    Page_alert pa;

    QFont ubuntuFont("Noto Sans KR");
    ubuntuFont.setStyleStrategy(QFont::PreferAntialias); // 부드러운 렌더링
    a.setFont(ubuntuFont);






    w.show();
    return a.exec();
}
