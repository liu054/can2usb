#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <QDebug>
#include <iostream>


#define GET_FIRMWARE_INFO   1
// #define CAN_MODE_LOOPBACK   0
#define CAN_SEND_MSG        1
#define CAN_GET_MSG         1
#define CAN_GET_STATUS      1

// 工作模式定义
// 0-正常模式，1-环回模式，2-静默模式，3-静默环回模式
enum CANMode {
    CAN_MODE_NORMAL = 0x00,
    CAN_MODE_LOOPBACK = 0x01,
    CAN_MODE_SILENT = 0x02,
    CAN_MODE_SILENT_LOOP = 0x03
};
// 终端电阻标志
// bit7为1则接入适配器内部终端电阻，否则不接入
#define CAN_TERMINAL_RESISTOR 0x80

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    // ui界面定义
    ui->setupUi(this);
    ui->comboBoxBaudrate->addItem("1000Kbps");
    ui->comboBoxBaudrate->addItem("500Kbps");
    ui->comboBoxBaudrate->addItem("250Kbps");
    ui->comboBoxBaudrate->addItem("125Kbps");
    ui->comboBoxBaudrate->addItem("100Kbps");
    ui->comboBoxBaudrate->setCurrentIndex(0);

    ui->comboBoxMode->addItem("普通模式");
    ui->comboBoxMode->addItem("环回模式");
    ui->comboBoxMode->addItem("静默模式");
    ui->comboBoxMode->addItem("静默环回模式");
    ui->comboBoxMode->setCurrentIndex(0);

    ui->pushButtonSend->setCheckable(true);

    ui->spinBoxID->setRange(0,0xFFFF);
    ui->spinBoxID->setDisplayIntegerBase(16);

    // 连接信号与槽
    canOpenMaster = new CanOpenMaster();
    //qDebug() << "2. 父对象:" << canOpenMaster->parent();
    receiveQthread = new QThread();
    canOpenMaster->moveToThread(receiveQthread);

    //如果按键是选中状态，就设置文本为停止
    //如果按键是未选中状态，就设置文本为选择
    connect(ui->pushButtonSend,&QPushButton::clicked,[=](){
        if(ui->pushButtonSend->isChecked()){
            ui->pushButtonSend->setText("发送");
        }else if(!ui->pushButtonSend->isChecked()){
            ui->pushButtonSend->setText("停止");
        }
    });

    // 接收数据线程
    connect(this,SIGNAL(startRevMsg(int)),canOpenMaster,SLOT(receiveDatas(int)));
    // 显示数据线程
    connect(canOpenMaster,SIGNAL(msgsReceived(const QVector<CAN_MSG>)),this,SLOT(showMsgsSlot(const QVector<CAN_MSG>)));
    // tempInfoLabel=new QLabel("",this);
    // tempInfoLabel->setMinimumWidth(300);

    // 扫描设备、界面中添加设备
    int DevNum = USB_ScanDevice(DevHandle);
    if(DevNum <= 0){
        ui->tempInfoLabel->setText("No device connected!");
        return;
    }
    for(int i=0;i<DevNum;i++){
        if(USB_OpenDevice(DevHandle[i])){
            for(int j=0;j<2;j++){
                ui->comboBoxDevCh->addItem(QString("[%1][CAN%2]").arg(DevHandle[i],8,16,QChar('0')).arg(j+1).toUpper());
            }
        }
        else{
                ui->tempInfoLabel->setText("Open device error!");
            }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_startCanBtn_clicked()
{
    //打开设备
    bool state = USB_OpenDevice(DevHandle[ui->comboBoxDevCh->currentIndex()]);
    if(!state){
        devHandleIndex = ui->comboBoxDevCh->currentIndex();
        ui->tempInfoLabel->setText("Open device error!");
        return;
    }
    //初始化配置CAN
    CAN_INIT_CONFIG CANConfig;
    int Baudrate = ui->comboBoxBaudrate->currentText().remove("Kbps").toInt()*1000;
    int ret0 = CAN_GetCANSpeedArg(DevHandle[0],&CANConfig, Baudrate);
    CANConfig.CAN_ABOM = 0;//禁止自动离线
    CANConfig.CAN_NART = 1;//禁止报文重传
    CANConfig.CAN_RFLM = 0;//FIFO满之后覆盖旧报文
    CANConfig.CAN_TXFP = 0;//发送请求决定发送顺序
    int ModeIndex =  ui->comboBoxMode->currentText().toInt();
    CANMode mode = static_cast<CANMode>(ModeIndex);
    CANConfig.CAN_Mode = mode | CAN_TERMINAL_RESISTOR;
    std::cout<<"CANConfig.CAN_ABOM:"<<(int)CANConfig.CAN_ABOM<<std::endl;
    std::cout<<"CANConfig.CAN_Mode:"<<(int)CANConfig.CAN_Mode<<std::endl;
    std::cout<<"CANConfig.CAN_NART:"<<(int)CANConfig.CAN_NART<<std::endl;
    std::cout<<"CANConfig.CAN_RFLM:"<<(int)CANConfig.CAN_RFLM<<std::endl;
    std::cout<<"CANConfig.CAN_TXFP:"<<(int)CANConfig.CAN_TXFP<<std::endl;
    std::cout<<"CANConfig.CAN_BRP:"<<(int)CANConfig.CAN_BRP<<std::endl;
    std::cout<<"CANConfig.CAN_BS1:"<<(int)CANConfig.CAN_BS1<<std::endl;
    std::cout<<"CANConfig.CAN_BS2:"<<(int)CANConfig.CAN_BS2<<std::endl;
    std::cout<<"CANConfig.CAN_SJW:"<<(int)CANConfig.CAN_SJW<<std::endl;
    int ret = CAN_Init(DevHandle[0],CANIndex,&CANConfig);
    if(ret != CAN_SUCCESS){
        qDebug()<<QString().sprintf("Config CAN failed!");
        return;
    }else{
        qDebug()<<QString().sprintf("Config CAN Success!");
    }


    GetMsgTimer = startTimer(100);
    //配置过滤器，必须配置，否则可能无法收到数据
    CAN_FILTER_CONFIG CANFilter;
    CANFilter.Enable = 1;
    CANFilter.ExtFrame = 0;
    CANFilter.FilterIndex = 0;
    CANFilter.FilterMode = 0;
    CANFilter.MASK_IDE = 0;
    CANFilter.MASK_RTR = 0;
    CANFilter.MASK_Std_Ext = 0;
    CAN_Filter_Init(DevHandle[0],CANIndex,&CANFilter);

    // 启动接收线程
    //CAN_MSG msg[1000];
    emit startRevMsg(DevHandle[devHandleIndex]);

    //延时
#ifndef OS_UNIX
    Sleep(100);
#else
    usleep(100*1000);
#endif
}


void MainWindow::timerEvent(QTimerEvent *event)
{
    if(event->timerId()==GetMsgTimer){
        CAN_MSG msg[1000];
        //int MsgNum = CAN_GetMsg(DevHandle[0],CANIndex,msg);
        int MsgNum = CAN_GetMsgWithSize(DevHandle[0],CANIndex,msg,1000);
        ShowMsg(msg,MsgNum);
    }
}

void MainWindow::ShowMsg(CAN_MSG *pMsg,int MsgNum)
{
    for(int i=0;i<MsgNum;i++){
        QString str;
        // 判断方向
        if(pMsg[i].RemoteFlag&0x80){
            str="发送：";
        }else{
            str="接收：";
        }
        str += QString("[0x%1]").arg(pMsg[i].ID,8,16,QChar('0'));// .arg(要格式化的值, 总宽度, 进制基数, 填充字符)

        for(int k=0;k<pMsg[i].DataLen;k++){
            str += QString("%1 ").arg(pMsg[i].Data[k],2,16,QChar('0'));
        }
        //std::cout<<str.toStdString()<<std::endl;
        ui->textBrowser->append(str);
    }
}

void MainWindow::on_pushButtonSend_clicked()
{
}


void MainWindow::on_pushButtonSend_clicked(bool checked)
{
    // if(ui->pushButtonSend->isChecked()){
        CAN_MSG msg;
        msg.ID = ui->spinBoxID->value();
        msg.ExternFlag = ui->comboBoxIDType->currentIndex();
        msg.RemoteFlag = 0;
        msg.DataLen=0;
        QStringList dataList = ui->lineEditData->text().simplified().split(" ");
        for(int i=0;i<qMin(8,dataList.length());i++){
            msg.Data[msg.DataLen++] = dataList.at(i).toUInt(NULL,16);
        }
        int ret = CAN_SendMsg(DevHandle[0],CANIndex,&msg,1);
        //Sleep(100);
        if(ret != 1){
            QMessageBox::warning(this,tr("警告"),tr("发送CAN数据失败！"));
            return;
        }
        ShowMsg(&msg,1);
    // }

}

// 发送速度指令
void MainWindow::on_sendVelPushButton_clicked()
{
    float velToEnlarge,accelToEnlarge;
    int16_t velCmdToHex,accelCmdToHex;
    CAN_MSG msg;
    canOpenMaster->velCommandToEnlarge(ui->velLineEdit->text().toFloat(),velToEnlarge);
    canOpenMaster->valueToHex(velToEnlarge,velCmdToHex);
    canOpenMaster->accelCommandToEnlarge(ui->accelLineEdit->text().toFloat(),accelToEnlarge);
    canOpenMaster->valueToHex(accelToEnlarge,accelCmdToHex);
    bool res = canOpenMaster->sendVelocityCommand(DevHandle[devHandleIndex],ui->IDlineEdit->text().toInt(),msg,velCmdToHex, accelCmdToHex);
    ShowMsg(&msg,1);
}

// 启动电机
void MainWindow::on_startBtn_clicked()
{
    CAN_MSG msg;
    int nodeId = ui->IDlineEdit->text().toInt();
    int16_t nodeIdToHex;
    canOpenMaster->valueToHex(nodeId,nodeIdToHex); //转换成十六进制
    canOpenMaster->startNode(DevHandle[devHandleIndex],nodeIdToHex,msg);
    ShowMsg(&msg,1);
}

// 电机停止
void MainWindow::on_stopBtn_clicked()
{
    CAN_MSG msg;
    int nodeId = ui->IDlineEdit->text().toInt();
    int16_t nodeIdToHex;
    canOpenMaster->valueToHex(nodeId,nodeIdToHex);
    canOpenMaster->stopNode(DevHandle[devHandleIndex],nodeIdToHex,msg);
    ShowMsg(&msg,1);
}

// 发送位置指令
void MainWindow::on_sendPosPushButton_clicked()
{
    float posToEnlarge,velToEnlarge;
    int16_t velCmdToHex,posCmdToHex;
    CAN_MSG msg;
    canOpenMaster->posCommandToEnlarge(ui->velLineEdit->text().toFloat(),posToEnlarge);
    canOpenMaster->valueToHex(posToEnlarge,posCmdToHex);

    // 速度
    canOpenMaster->velInPosCmdToEnlarge(ui->accelLineEdit->text().toFloat(),velToEnlarge);
    canOpenMaster->valueToHex(velToEnlarge,velCmdToHex);
    bool res = canOpenMaster->sendPositionCommand(DevHandle[devHandleIndex],ui->IDlineEdit->text().toInt(),msg,posCmdToHex, velCmdToHex);
    ShowMsg(&msg,1);
}

// 发送电流指令
void MainWindow::on_senCurPushButton_clicked()
{
    float curToEnlarge;
    int16_t curCmdToHex;
    CAN_MSG msg;
    canOpenMaster->currentCommandToEnlarge(ui->curLineEdit->text().toFloat(),curToEnlarge);
    canOpenMaster->valueToHex(curToEnlarge,curCmdToHex);
    bool res = canOpenMaster->sendCurrentCommand(DevHandle[devHandleIndex],ui->IDlineEdit->text().toInt(),msg,curCmdToHex);
    ShowMsg(&msg,1);
}

void MainWindow::showMsgsSlot(QVector<CAN_MSG> msgs){
    for(int i=0;i<msgs.size();i++){
        QString str;
        // 判断方向
        if(msgs[i].RemoteFlag&0x80){
            str="发送：";
        }else{
            str="接收：";
        }
        str += QString("[0x%1]").arg(msgs[i].ID,8,16,QChar('0'));// .arg(要格式化的值, 总宽度, 进制基数, 填充字符)

        for(int k=0;k<msgs[i].DataLen;k++){
            str += QString("%1 ").arg(msgs[i].Data[k],2,16,QChar('0'));
        }
        //std::cout<<str.toStdString()<<std::endl;
        ui->textBrowser->append(str);
    }
}
