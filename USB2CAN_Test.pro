#-------------------------------------------------
#
# Project created by QtCreator 2018-05-14T16:17:54
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = USB2CAN_Test
TEMPLATE = app

win32{
    message($$QT_ARCH)
    contains(QT_ARCH, i386) {
        LIBS += -L$$PWD/libs/windows/x86_32 -lUSB2XXX
    } else {
        LIBS += -L$$PWD/libs/windows/x86_64 -lUSB2XXX
    }
}

unix:!macx{
    message($$QMAKE_HOST.arch)
    unix:contains(QMAKE_HOST.arch, x86_64){
        LIBS += -L$$PWD/libs/linux/x86_64 -lUSB2XXX
    }
    unix:contains(QMAKE_HOST.arch, x86){
        LIBS += -L$$PWD/libs/linux/x86 -lUSB2XXX
    }
    unix:contains(QMAKE_HOST.arch, aarch64){
        LIBS += -L$$PWD/libs/linux/aarch64 -lUSB2XXX
    }
    unix:contains(QMAKE_HOST.arch, armv7){
        LIBS += -L$$PWD/libs/linux/armv7 -lUSB2XXX
    }
    unix:contains(QMAKE_HOST.arch, mips64){
        LIBS += -L$$PWD/libs/linux/mips64 -lUSB2XXX
    }
}
macx{
    message($$QT_ARCH)
    unix:contains(QT_ARCH, x86_64){
        LIBS += -L$$PWD/libs/mac_os/x86_64 -lUSB2XXX
    }
    unix:contains(QT_ARCH, arm64){
        LIBS += -L$$PWD/libs/mac_os/arm64 -lUSB2XXX
    }
}


!win32: DEFINES += OS_UNIX


SOURCES += main.cpp\
        candevicemanager.cpp \
        canopenmaster.cpp \
        connection.cpp \
        hexspinbox.cpp \
        mainwindow.cpp

HEADERS  += \
    candevicemanager.h \
    canopenmaster.h \
    connection.h \
    datas_type.h \
    hexspinbox.h \
    mainwindow.h \
    usb2can.h \
    usb2canfd.h \
    usb_device.h

FORMS    += mainwindow.ui \
    connection.ui
