#include "candevicemanager.h"

CanDevicemanager::CanDevicemanager() {}

CanDevicemanager::~CanDevicemanager(){}


// 扫描设备
bool  CanDevicemanager::scanDevices(QVector<DeviceInfo> &deviceInfo){
    //QVector<DeviceInfo> res;
    int devHandle[10];
    HARDWARE_INFO hardwareInfos[10]= {};

    // 扫描设备
    int devNum = USB_ScanDevice(devHandle);
    //
    for(int i = 0; i<devNum;++i){
        if(USB_OpenDevice(devHandle[i])){
            unsigned char isOk = DEV_GetHardwareInfo(devHandle[i], &hardwareInfos[i]);
            if(isOk == 0)
            {
                deviceInfo.append({devHandle[i], hardwareInfos[i].CANChannelNum});
            }
        }
    }
    return true;
}

// 打开某个设备
bool CanDevicemanager::openDevice(int devHandle){
    bool state = USB_OpenDevice(devHandle);
    if(!state){
        return false;
    }
    return true;
}

// 初始化设备
bool CanDevicemanager::initCanBus(int devHandle,CAN_INIT_CONFIG CANConfig,int Baudrate){
    int ret0 = CAN_GetCANSpeedArg(devHandle,&CANConfig, Baudrate);
    CANConfig.CAN_ABOM = 0;//禁止自动离线
    CANConfig.CAN_NART = 1;//禁止报文重传
    CANConfig.CAN_RFLM = 0;//FIFO满之后覆盖旧报文
    CANConfig.CAN_TXFP = 0;//发送请求决定发送顺序
    CANConfig.CAN_Mode = CANConfig.CAN_Mode | CAN_TERMINAL_RESISTOR;

    //配置过滤器，必须配置，否则可能无法收到数据
    CAN_FILTER_CONFIG CANFilter;
    CANFilter.Enable = 1;
    CANFilter.ExtFrame = 0;
    CANFilter.FilterIndex = 0;
    CANFilter.FilterMode = 0;
    CANFilter.MASK_IDE = 0;
    CANFilter.MASK_RTR = 0;
    CANFilter.MASK_Std_Ext = 0;
    CAN_Filter_Init(devHandle,CANIndex,&CANFilter);

    int ret = CAN_Init(devHandle,CANIndex,&CANConfig);

    if(ret != CAN_SUCCESS){
        return false;
    }else{
        return true;
    }
}

