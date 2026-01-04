#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "usb2can.h"
#include <QMainWindow>
#include <QMessageBox>
#include "candevicemanager.h"
#include "canopenmaster.h"
#include <QThread>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void timerEvent(QTimerEvent *event);
    void ShowMsg(CAN_MSG *pMsg,int MsgNum);

private slots:
    void on_startCanBtn_clicked();

    void on_pushButtonSend_clicked();

    void on_pushButtonSend_clicked(bool checked);

    void on_sendVelPushButton_clicked();

    void on_stopBtn_clicked();

    void on_sendPosPushButton_clicked();

    void on_startBtn_clicked();

    void on_senCurPushButton_clicked();


    // 显示数据
    void showMsgsSlot(QVector<CAN_MSG> msgs);

signals:
    void startRevMsg(int dev);
private:
    Ui::MainWindow *ui;
    CanDeviceManager *canDeviceManger;
    CanOpenMaster *canOpenMaster;
    QThread *receiveQthread = nullptr;
    int devHandleIndex;
    int DevHandle[10];
    //int CANIndex = 0; //USB2XXX只支持一个通道，所以该参数必须为0
    int GetMsgTimer;
    //QLabel *tempInfoLabel = nullptr;
};

#endif // MAINWINDOW_H
