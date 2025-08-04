#include "page_iot.h"
#include "ui_page_iot.h"
#include "mainwindow.h"

//드래그이벤트
#include <QScroller>
//애니메이션
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>

Page_Iot::Page_Iot
    (MainWindow* mw,QWidget *parent, EnvironmentType env)
    : QWidget(parent)
    , ui(new Ui::Page_Iot)
    ,  mainWindowRef(mw)
{
    ui->setupUi(this);

    connect(ui->Btn_fake, &QPushButton::clicked, this, &Page_Iot::on_Btn_fake_clicked);

    // Btn 그룹화
    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();

    //_power버튼들
    for (QPushButton* btn : buttons) {
        if (btn->objectName().endsWith("_power")) {
            connect(btn, &QPushButton::clicked, this, &Page_Iot::onAnyPowerButtonClicked);
        }
    }
    // _up,down버튼들
    for (QPushButton* btn : buttons) {
        if (btn->objectName().endsWith("_up") || btn->objectName().endsWith("_down")) {
            connect(btn, &QPushButton::clicked, this, &Page_Iot::onAnyUpDownButtonClicked);
        }
    }


    if (env == Wallpad) {
        this->setFixedSize(805, 720);
        ui->frame_mob_gogout->hide();
        ui->frame_mob_heater->hide();
        ui->frame_mob_room1->hide();
        ui->frame_mob_room2->hide();
    } else {
        this->setFixedSize(420, 720);
        ui->frame_wall_favorite->hide();
        ui->frame_wall_room2->hide();
        ui->frame_wall_room1->hide();
        ui->frame_wall_dash->hide();
        QScroller::grabGesture(ui->scrollArea_iot->viewport(),
                               QScroller::LeftMouseButtonGesture);
    }


}

//_power버튼 누르면 해당 프레임 비활성화
void Page_Iot::onAnyPowerButtonClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    // 상위 프레임 탐색
    QWidget* parent = button;
    while (parent && !qobject_cast<QFrame*>(parent)) {
        parent = parent->parentWidget();
    }

    if (QFrame* frame = qobject_cast<QFrame*>(parent)) {
        // 현재 opacity effect 가져오기
        auto* currentEffect = qobject_cast<QGraphicsOpacityEffect*>(frame->graphicsEffect());

        if (currentEffect) {
            // 애니메이션으로 opacity 1.0 복원
            QPropertyAnimation* anim = new QPropertyAnimation(currentEffect, "opacity");
            anim->setDuration(300);
            anim->setStartValue(currentEffect->opacity());
            anim->setEndValue(1.0);
            anim->start(QAbstractAnimation::DeleteWhenStopped);

            // 버튼 제외하고 모두 다시 활성화
            QList<QWidget*> children = frame->findChildren<QWidget*>();
            for (QWidget* w : children) {
                if (!w->objectName().endsWith("_power"))
                    w->setDisabled(false);
            }

            // 효과 제거 (나중에)
            connect(anim, &QPropertyAnimation::finished, frame, [=]() {
                frame->setGraphicsEffect(nullptr);
            });
        } else {
            // 새 opacity 효과 생성
            QGraphicsOpacityEffect* effect = new QGraphicsOpacityEffect(frame);
            frame->setGraphicsEffect(effect);

            // 애니메이션으로 opacity 낮춤
            QPropertyAnimation* anim = new QPropertyAnimation(effect, "opacity");
            anim->setDuration(300);
            anim->setStartValue(1.0);
            anim->setEndValue(0.4);  // 흐려진 정도
            anim->start(QAbstractAnimation::DeleteWhenStopped);

            // 버튼 제외한 위젯 모두 비활성화
            QList<QWidget*> children = frame->findChildren<QWidget*>();
            for (QWidget* w : children) {
                if (!w->objectName().endsWith("_power"))
                    w->setDisabled(true);
            }
        }
    }
}
void Page_Iot::initializeEnv(EnvironmentType env) {

    if (env == Wallpad) {
        this->setFixedSize(805, 720);
        ui->frame_mob_gogout->hide();
        ui->frame_mob_heater->hide();
        ui->frame_mob_room1->hide();
        ui->frame_mob_room2->hide();
    } else {
        this->setFixedSize(420, 720);
        ui->frame_wall_favorite->hide();
        ui->frame_wall_room2->hide();
        ui->frame_wall_room1->hide();
        ui->frame_wall_dash->hide();
        QScroller::grabGesture(ui->scrollArea_iot->viewport(),
                               QScroller::LeftMouseButtonGesture);
    }
}




//_up,down버튼 누르면 해당 프레임에 lcd값 바뀜
void Page_Iot::onAnyUpDownButtonClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    bool isUp = button->objectName().endsWith("_up");
    bool isDown = button->objectName().endsWith("_down");

    if (!isUp && !isDown) return;

    // 버튼의 부모 중 QFrame을 찾음
    QWidget* parent = button;
    while (parent && !qobject_cast<QFrame*>(parent)) {
        parent = parent->parentWidget();
    }

    if (QFrame* frame = qobject_cast<QFrame*>(parent)) {
        QList<QLCDNumber*> lcds = frame->findChildren<QLCDNumber*>();
        for (QLCDNumber* lcd : lcds) {
            if (lcd->objectName().startsWith("lcd")) {
                int value = static_cast<int>(lcd->value());
                value += (isUp ? 1 : -1);
                lcd->display(value);
            }
        }
    }
}

void Page_Iot::on_Btn_fake_clicked()
{
    if (mainWindowRef)
        mainWindowRef->goToPage(1);  // 원하는 페이지 인덱스
}

Page_Iot::~Page_Iot()
{
    delete ui;
}
