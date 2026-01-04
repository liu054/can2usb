#ifndef CANOPENMASTER_H
#define CANOPENMASTER_H

#include "candevicemanager.h"

class CanDeviceManager;

class CanOpenMaster : public QObject
{
    Q_OBJECT

public:
    CanOpenMaster();
    ~CanOpenMaster();

    // CANopen 操作
    bool startNode(int DevHandle,int16_t nodeId,CAN_MSG &msg); // 发送 NMT 启动命令
    bool stopNode(int DevHandle,int16_t nodeId,CAN_MSG &msg);  // 发送 NMT 停止命令
    // 发送数据 准备工作
    void valueToHex(int value,int16_t& valueToHex);

    void velCommandToEnlarge(float value,float &res);
    void accelCommandToEnlarge(float value,float &res);
    void currentCommandToEnlarge(float value,float &res);
    void posCommandToEnlarge(float value,float &res);
    void velInPosCmdToEnlarge(float value,float &res);

    // 发送指令
    bool sendVelocityCommand(int DevHandle,int nodeId,CAN_MSG &msg,float velCmd, float accelCmd = 10.0f);
    bool sendCurrentCommand(int DevHandle,int nodeId,CAN_MSG &msg,float currentCmd);
    bool sendPositionCommand(int DevHandle,int nodeId,CAN_MSG &msg,float angleCmd, float velCmd = 5.0f);

    // 接收数据
private slots:
    void receiveDatas(int DevHandle);

    // 解析数据


    //     // 状态
    //     //bool isConnected() const { return isOpen();}
    //     int getNodeId() const { return m_nodeId; }

signals:
    void msgsReceived(const QVector<CAN_MSG>& msgs);
    //     void connectionStatusChanged(bool connected);
    //     void errorOccurred(const QString &error);

    // private slots:

    //     void onDeviceStatusChanged(bool isOpen);
private:
    CanDeviceManager *m_deviceManager;
    float velSendFactor = 100; // RPDO中速度的放大倍数
    float accelSendFactor = 100; // RPDO中加速度的放大倍数
    float currentSendFactor = 100; // RPDO中电流的放大倍数
    float posSendFactor = 100; // RPDO中角度的放大倍数
    float velInPosSendFactor = 100; // RPDO中位置控制时速度的放大倍数
    float velMax = 5.5;      // 速度最大值
    float accelMax = 10;      // 加速度最大值
    float currentMax = 7.5;      // 电流最大值
    float posMax = 360;      // 角度最大值
    float velInPosCmdMax = 5; // 位置环控制时最大速度
};


#endif // CANOPENMASTER_H
