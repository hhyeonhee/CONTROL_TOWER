#ifndef PAGE_ALERT_H
#define PAGE_ALERT_H

#include "ui_page_alert.h"
#include <QWidget>
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QSvgWidget>


namespace Ui {
class Page_alert;
}

class Page_alert : public QWidget
{
    Q_OBJECT

public:
    explicit Page_alert(QWidget *parent = nullptr);
    ~Page_alert();



protected:
    void resizeEvent(QResizeEvent *event) override;

signals:

private:
    Ui::Page_alert *ui;
    QMediaPlayer *player;
    QVideoWidget *videoWidget;

private slots:

    void updateSvgBanner();
    void adjustLayoutMargins();
    void on_Btn_call_clicked();
};

#endif // PAGE_ALERT_H
