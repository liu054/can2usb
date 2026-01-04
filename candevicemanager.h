#include <QObject>
#include <QTimer>
#include "usb_device.h"
#include "usb2can.h"
#include "datas_type.h"

#ifndef CANDEVICEMANAGER_H
#define CANDEVICEMANAGER_H

// 终端电阻标志
// bit7为1则接入适配器内部终端电阻，否则不接入
#define CAN_TERMINAL_RESISTOR 0x80

struct DeviceInfo {
    int index;   // 第几个设备
    int channel; // can通道数量
};
// 设备管理类
class CanDevicemanager : public QObject
{
    Q_OBJECT
public:


public:
    CanDevicemanager();
    ~CanDevicemanager();

    bool isOpen();

    // 设备管理
    bool scanDevices(QVector<DeviceInfo> &deviceInfo); // 扫描设备
    bool openDevice(int devHandle);    // 打开设备
//     void closeDevice();
    bool initCanBus(int devHandle,CAN_INIT_CONFIG CANConfig,int Baudrate); // 初始化设备


private:

    int m_nodeId = 1;

    QTimer *m_receiveTimer;
    bool parseTpdo(const CanData::CanFrame &frame, CanData::TpdoData &outData);

};




#endif // CANDEVICEMANAGER_H
