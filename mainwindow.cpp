#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "page_iot.h"
#include "page_alert.h"

#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 프로그램 시작 또는 버튼 클릭 시 환경 선택
    showIotWithEnvDialog();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::goToPage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}

void MainWindow::showIotWithEnvDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("환경 선택");
    dialog.setFixedSize(250, 150);

    QPushButton* wallpadBtn = new QPushButton("월패드", &dialog);
    QPushButton* mobileBtn = new QPushButton("모바일", &dialog);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->addWidget(wallpadBtn);
    layout->addWidget(mobileBtn);

    EnvironmentType selectedEnv = Mobile;  // 기본값

    connect(wallpadBtn, &QPushButton::clicked, [&]() {
        selectedEnv = Wallpad;
        dialog.accept();
    });
    connect(mobileBtn, &QPushButton::clicked, [&]() {
        selectedEnv = Mobile;
        dialog.accept();
    });

    if (dialog.exec() == QDialog::Accepted) {
        // 이미 레이아웃이 있다면 setLayout() 금지 → 바로 layout()->addWidget() 사용
        if (ui->page_0->layout()) {
            Page_Iot* iotPage = new Page_Iot(this, nullptr, selectedEnv);
            ui->page_0->layout()->addWidget(iotPage);
        }

        if (ui->page_1->layout()) {
            Page_alert* alertPage = new Page_alert(this);
            ui->page_1->layout()->addWidget(alertPage);
        }

        ui->stackedWidget->setCurrentIndex(0);
    }

    qDebug() << "스택 개수:" << ui->stackedWidget->count();
    qDebug() << "현재 인덱스:" << ui->stackedWidget->currentIndex();
}
