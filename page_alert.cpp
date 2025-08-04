#include "page_alert.h"
#include "ui_page_alert.h"
#include <QPixmap>
#include <QWidget>
#include <QDateTime>
#include <QMovie>
#include <QIcon>
#include <QSize>
#include <QTimer>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QUrl>
#include <QFileinfo>
#include <QVideoWidget>
#include <QDebug>
#include <QSvgRenderer>
#include <QPainter>

Page_alert::Page_alert(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Page_alert)
{
    ui->setupUi(this);

    videoWidget = new QVideoWidget(ui->widgetvideo);


    // [1] QWidget 배경 이미지 적용
    this->setAttribute(Qt::WA_StyledBackground);

    adjustLayoutMargins();

    // 상위 아파트 이미지
    ui->svgBanner->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    // widget_4 (Btn_call 포함)는 고정 크기
    ui->widget_4->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->Btn_call->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    ui->svgBanner->setMinimumHeight(100);
    ui->svgBanner->setMinimumWidth(300);

    ui->svgBanner->load(QString(":/iconimg/icons/banner.svg"));

    // layout 비율 설정
    // ui->horizontalLayout->setStretch(0, 8);  // label_banner
    // ui->horizontalLayout->setStretch(1, 1);  // widget_4
    // ui->horizontalLayout->setStretch(0, 4);  // label_banner
    // ui->horizontalLayout->setStretch(1, 1);  // 다른 요소들


    // 1. 폰트 스타일 다듬기
    QFont font;
    font.setFamily("Gmarket Sans TTF");
    font.setPointSize(13);                // 너무 크지 않게
    font.setBold(false);                 // 과도한 굵기 제거
    ui->label_loc->setFont(font);

    // 2. 여백 추가
    ui->label_loc->setContentsMargins(10, 10, 10, 10);

    // 3. HTML 텍스트로 강조 정리
    ui->label_loc->setText(
        "<b>[101동 202호]</b>에서 화재가 발생했습니다.<br>"
        "해당 위치에 계신 분은 <span style='color:red; font-weight:bold;'>즉시 대피</span>하시기 바랍니다!"
        );

    // 4. 배경색 + 테두리 + 부드러운 스타일 적용
    ui->label_loc->setStyleSheet(R"(
        QLabel {
            background-color: #fffbe6;      /* 연한 노랑 배경 */
            color: #222222;                 /* 진한 회색 텍스트 */
            border: 1px solid #dddddd;
            border-radius: 8px;
        }
    )");

    // 줄 바꿈 가능하게
    ui->label_loc->setWordWrap(true);
    ui->label_loc->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);


    // 대피용 지도
    ui->label_exit->setScaledContents(true);
    QPixmap escape_map = QPixmap(":/iconimg/icons/map.jpg");

    QPixmap scaled = escape_map.scaled(
        ui->label_exit->size(),
        Qt::KeepAspectRatioByExpanding,
        Qt::FastTransformation);

    ui->label_exit->setPixmap(scaled);

    ui->horizontalLayout_3->setStretch(0, 1);  // label_exit
    ui->horizontalLayout_3->setStretch(1, 1);  // widgetvideo

    // 비디오 위젯
    ui->widgetvideo->setMinimumSize(0, 0);  // 최소 사이즈 설정
    ui->widgetvideo->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);  // 최대 사이즈 제한 해제
    ui->widgetvideo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // widgetvideo가 null이 아니고 layout이 없을 때만 적용
    if (ui->widgetvideo && ui->widgetvideo->layout() == nullptr) {
        QVBoxLayout *layout = new QVBoxLayout(ui->widgetvideo);
        layout->setContentsMargins(0, 0, 0, 0);

        videoWidget = new QVideoWidget(ui->widgetvideo);
        videoWidget ->setGeometry(ui->widgetvideo->rect());
        videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        layout->addWidget(videoWidget);
        // videoWidget->show();
    }

    player = new QMediaPlayer(this);
    player->setVideoOutput(videoWidget);

    QString videoPath = "qrc:/video/video/exit_instruction.mp4";
    player->setSource(QUrl(videoPath));
    player->setLoops(QMediaPlayer::Infinite);
    player->play();

    connect(player, &QMediaPlayer::errorOccurred, this, [](QMediaPlayer::Error error, const QString &errorString){
        qWarning() << "재생 오류:" << error << errorString;
    });

    // [3] 소방서 연결 버튼
    ui->Btn_call->setIcon(QIcon(":/iconimg/icons/emergency.png"));
    ui->Btn_call->setIconSize(QSize(90,90));
    ui->Btn_call->setStyleSheet("QPushButton {padding: 0px; border: none; }");

    connect(ui->Btn_call, &QPushButton::clicked, this, []() {

        qDebug(" 소방서 연결 버튼 클릭됨!");
    });

    // QTimer *blink = new QTimer(this);
    // connect(blink, &QTimer::timeout, this, [=]() {
    //     static bool visible = true;
    //     ui->Btn_call->setVisible(visible);
    //     // ui->Btn_call->setVisible(false);
    //     visible = !visible;
    // });
    // blink->start(500);  // 0.5초 간격 깜빡임

    // 1. Opacity 효과 생성
    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->Btn_call);
    ui->Btn_call->setGraphicsEffect(effect);

    // 2. Opacity를 애니메이션으로 조절
    QPropertyAnimation *anim = new QPropertyAnimation(effect, "opacity");
    anim->setDuration(500); // 0.5초 동안
    anim->setStartValue(1.0); // 불투명
    anim->setEndValue(0.0); // 투명
    anim->setLoopCount(-1); // 무한 반복
    anim->start();

    // Flow_Text
    QTimer::singleShot(0, this, [=]() {
        QString text = "🚨 화재 발생! 옥상으로 가지 마십시오! 화재 발생 시 옥상으로 피난하지 마시고, 계단을 통해 지상으로 안전하게 대피하세요. 관리사무소에 즉시 연락하세요.";
        ui->label_text->setText(text);

        QFont font;
        font.setFamily("Gmarket Sans TTF");
        font.setPointSize(18);
        font.setBold(true);
        ui->label_text->setFont(font);

        ui->label_text->adjustSize();
        ui->label_text->setParent(this);
        ui->label_text->show();
        ui->label_text->raise();

        int labelWidth = ui->label_text->width();
        int labelHeight = ui->label_text->height();
        int startX = this->width();                 // 왼쪽
        int endX = -labelWidth;                     //오른쪽
        int y = height() - labelHeight - 30;

        ui->label_text->move(startX, y);

        QPropertyAnimation *anim = new QPropertyAnimation(ui->label_text, "pos", this);
        anim->setStartValue(QPoint(startX, y));
        anim->setEndValue(QPoint(endX, y));
        anim->setDuration(20000);
        anim->setLoopCount(-1);
        anim->setEasingCurve(QEasingCurve::Linear);
        anim->start();
    });

    // 현재 시각 표시
    // QString now = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    // ui->label_3->setText(now);
    // ui->label_3->setStyleSheet("color: red; font-size: 14px;");
}

void Page_alert::on_Btn_call_clicked()
{

}

void Page_alert::adjustLayoutMargins()
{
    // 프레임 및 위젯 마진 제거
    if (ui->frame->layout()) ui->frame->layout()->setContentsMargins(0, 0, 0, 0);
    if (ui->frame_2->layout()) ui->frame_2->layout()->setContentsMargins(0, 0, 0, 0);
    ui->widget_2->setContentsMargins(0, 0, 0, 0);
    if (ui->widget_3->layout()) ui->widget_3->layout()->setContentsMargins(0, 0, 0, 0);

    // 수평 레이아웃 간격 최소화
    ui->horizontalLayout->setSpacing(4);
    ui->horizontalLayout_2->setSpacing(4);
    ui->horizontalLayout_3->setSpacing(4);

    // 라벨 내부 마진 제거
    ui->label_loc->setContentsMargins(0, 0, 0, 0);
    ui->label_text->setContentsMargins(0, 0, 0, 0);
}

// void Page_alert::updateSvgBanner()
// {
//     QSize bannerSize = ui->label_banner->size();
//     if (bannerSize.width() <= 0 || bannerSize.height() <= 0)
//         return;

//     // 디바이스 픽셀 비율 반영
//     qreal ratio = this->devicePixelRatioF();  // QWidget 기준 화면 배율
//     QSize scaledSize = bannerSize * ratio;

//     QPixmap pixmap(scaledSize);
//     pixmap.setDevicePixelRatio(ratio);
//     pixmap.fill(Qt::transparent);

//     QSvgRenderer renderer(QString(":/iconimg/icons/banner.svg"));
//     QPainter painter(&pixmap);
//     renderer.render(&painter, QRect(QPoint(0, 0), scaledSize));

//     ui->label_banner->setPixmap(pixmap);
//     ui->label_banner->setScaledContents(false);  // 직접 조절한 경우 false
//     ui->label_banner->setAlignment(Qt::AlignCenter);
// }

void Page_alert::updateSvgBanner()
{

    // QSvgRenderer tempRenderer(QString(":/iconimg/icons/banner.svg"));

    // qDebug() << "--- updateSvgBanner() 진단 시작 ---";
    // qDebug() << "1. 라벨 현재 크기:" << ui->svgBanner->size();
    // qDebug() << "2. SVG 렌더러 유효성:" << tempRenderer.isValid();
    // qDebug() << "3. SVG defaultSize:" << tempRenderer.defaultSize();
    // qDebug() << "4. SVG viewBox:" << tempRenderer.viewBox();
    // qDebug() << "---------------------------------";

    // QSize bannerSize = ui->svgBanner->size();
    // if (!bannerSize.isValid() || bannerSize.isEmpty())
    //     return;

    // qreal dpr = this->devicePixelRatioF();
    // QPixmap pixmap(bannerSize * dpr);
    // pixmap.setDevicePixelRatio(dpr);
    // pixmap.fill(Qt::transparent);

    // QPainter painter(&pixmap);
    // painter.setRenderHint(QPainter::Antialiasing, true);

    // QSvgRenderer renderer(QString(":/iconimg/icons/banner.svg"));

    // // --- 여기가 핵심 (최종 수정) ---

    // // 1. SVG의 기본 크기(width, height 속성)를 가져옵니다.
    // //    이 방법이 viewBox가 없는 SVG 파일에 훨씬 안정적입니다.
    // QSize svgSize = renderer.defaultSize();

    // // 2. 가져온 크기가 유효한지 확인합니다. (매우 중요)
    // if (!svgSize.isValid()) {
    //     qWarning() << "SVG 파일의 크기(width, height)를 읽을 수 없습니다! 파일 점검이 필요합니다.";
    //     return; // 크기를 알 수 없으면 렌더링을 중단합니다.
    // }

    // // 3. Viewport와 Window 설정
    // painter.setViewport(pixmap.rect());
    // painter.setWindow(0, 0, svgSize.width(), svgSize.height()); // QRect(QPoint(0,0), svgSize)와 동일

    // // 4. 렌더링
    // renderer.render(&painter);
    // // --- 핵심 끝 ---

    // ui->label_banner->setPixmap(pixmap);
    // ui->label_banner->setScaledContents(false);
    // ui->label_banner->setAlignment(Qt::AlignCenter); // 픽스맵이 꽉 차므로 정렬은 사실상 의미 없습니다.
}


void Page_alert::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // 배너 SVG 다시 그리기
    // updateSvgBanner();

    // 비디오 위치 업데이트
    if (videoWidget && ui->widgetvideo)
        videoWidget->setGeometry(ui->widgetvideo->rect());
}


Page_alert::~Page_alert()
{
    delete ui;
}
