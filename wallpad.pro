QT += core gui widgets svg svgwidgets
QT += multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    iot_device.cpp \
    main.cpp \
    mainwindow.cpp \
    page_alert.cpp \
    page_iot.cpp

HEADERS += \
    iot_device.h \
    mainwindow.h \
    page_alert.h \
    page_iot.h

FORMS += \
    iot_device.ui \
    mainwindow.ui \
    page_alert.ui \
    page_iot.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


RESOURCES += \
    imgs.qrc

DISTFILES +=
