#ifndef PAGE_IOT_H
#define PAGE_IOT_H

#include "mainwindow.h"
#include <QWidget>

enum EnvironmentType {
    Wallpad = 0,
    Mobile = 1
};
class MainWindow;

namespace Ui {
class Page_Iot;
}

class Page_Iot : public QWidget
{
    Q_OBJECT

public:
    explicit Page_Iot(MainWindow* mw, QWidget *parent = nullptr, EnvironmentType env = Mobile);
    ~Page_Iot();

    // ✅ 환경 설정용 메서드 선언 추가
    void initializeEnv(EnvironmentType env);

private slots:
    //_power버튼
    void onAnyPowerButtonClicked();
    //_up,down버튼
    void onAnyUpDownButtonClicked();

    void on_Btn_fake_clicked();

private:
    Ui::Page_Iot *ui;
    MainWindow *mainWindowRef = nullptr;
};

#endif // PAGE_IOT_H
