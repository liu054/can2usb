#include "canopenmaster.h"
#include "datas_type.h"
CanOpenMaster::CanOpenMaster()
{
    // 初始化连接等...
}


CanOpenMaster::~CanOpenMaster(){}

// 发送 NMT 启动命令
bool CanOpenMaster::startNode(int DevHandle,int16_t nodeId,CAN_MSG &msg){
    //CAN_MSG msg;
    msg.ID = 0;         // 报文ID
    msg.ExternFlag = 0; // 数据帧
    msg.RemoteFlag = 0; // 标准帧
    msg.DataLen=2;      // 数据长度
    msg.Data[0]  = 01;  // 表示启动命令
    msg.Data[1]  = nodeId && 0xFF;
    int ret = CAN_SendMsg(DevHandle,CANIndex,&msg,1);
    if(ret != 1){
        return false;
    }
    return true;
}

// 发送 NMT 停止命令
bool CanOpenMaster::stopNode(int DevHandle,int16_t nodeId,CAN_MSG &msg){
    //CAN_MSG msg;
    msg.ID = 0;         // 报文ID
    msg.ExternFlag = 0; // 数据帧
    msg.RemoteFlag = 0; // 标准帧
    msg.DataLen=2;      // 数据长度
    msg.Data[0]  = 02;  // 表示停止命令
    msg.Data[1]  = nodeId && 0xFF;
    int ret = CAN_SendMsg(DevHandle,CANIndex,&msg,1);
    if(ret != 1){
        return false;
    }
    return true;
}

void CanOpenMaster::valueToHex(int value,int16_t& valueToHex){
    unsigned int unValue = static_cast<unsigned int>(value);
    int8_t lowByte = static_cast<int8_t>(unValue & 0xFF);
    int8_t highByte = static_cast<int8_t>(unValue >> 8 & 0xFF);
    valueToHex = (static_cast<int16_t>(highByte) << 8) | lowByte;
    //QString unValueToStr = QString::number(unValue, 16); // "ff"
    //valueToHex = unValueToStr.toUpper(); // "FF"
    //valueToInt16 = static_cast<int16_t>(value);
}

void CanOpenMaster::velCommandToEnlarge(float value,float& res){
    if(value>velMax){
        value = velMax;
    }
    else if(value < -velMax){
        value = - velMax;
    }
    res = value * velSendFactor;
}

void CanOpenMaster::accelCommandToEnlarge(float value,float& res){
    if(value>accelMax){
        value = accelMax;
    }
    else if(value < 0){
        value = 0;
    }
    res = value * accelSendFactor;
}

void CanOpenMaster::currentCommandToEnlarge(float value,float& res){
    if(value>currentMax){
        value = currentMax;
    }
    else if(value < -currentMax){
        value = -currentMax;
    }
    res = value * currentSendFactor;
}

void CanOpenMaster::posCommandToEnlarge(float value,float& res){
    if(value>posMax){
        value = posMax;
    }
    else if(value < 0){
        value = 0;
    }
    res = value * posSendFactor;
}

void CanOpenMaster::velInPosCmdToEnlarge(float value,float& res){
    if(value>velInPosCmdMax){
        value = velInPosCmdMax;
    }
    else if(value < 0){
        value = 0;
    }
    res = value * velInPosSendFactor;
}

bool CanOpenMaster::sendVelocityCommand(int DevHandle,int nodeId,CAN_MSG &msg,float velCmd, float accelCmd){
    float velEnlarged,accelEnlarged;
    int16_t velToHex,accelToHex;
    velCommandToEnlarge(velCmd,velEnlarged); // 速度指令按照缩放系数放大
    valueToHex(velEnlarged,velToHex); // 速度指令转换成十六进制
    accelCommandToEnlarge(accelCmd,accelEnlarged); // 加速度指令按照缩放系数放大
    valueToHex(accelEnlarged,accelToHex); // 减速度指令转换成十六进制
    //CAN_MSG msg;
    msg.ID = 200|nodeId;         // 报文ID
    msg.ExternFlag = 0; // 数据帧
    msg.RemoteFlag = 0; // 标准帧
    msg.DataLen=8;      // 数据长度
    msg.Data[0]  = velToHex & 0xFF;   // 字节0和1表示输出侧转速设定值，单位0.01rpm，字节0表示速度低八位
    msg.Data[1]  = (velToHex >> 8) & 0xFF;
    msg.Data[2]  =  0;
    msg.Data[3]  = accelToHex  & 0xFF; // 低八位
    msg.Data[4]  = (accelToHex >> 8)  & 0xFF; // 低八位
    msg.Data[5]  = msg.Data[6]  = msg.Data[7]  = 0;
    int ret = CAN_SendMsg(DevHandle,CANIndex,&msg,1);
    if(ret != 1){
        return false;
    }
    return true;

}

bool CanOpenMaster::sendCurrentCommand(int DevHandle,int nodeId,CAN_MSG &msg,float currentCmd){
    float currentEnlarged;
    int16_t currentToHex;
    currentCommandToEnlarge(currentCmd,currentEnlarged);
    valueToHex(currentEnlarged,currentToHex);
    //CAN_MSG msg;
    msg.ID = 200|nodeId;         // 报文ID
    msg.ExternFlag = 0; // 数据帧
    msg.RemoteFlag = 0; // 标准帧
    msg.DataLen=8;      // 数据长度
    msg.Data[0]  = currentToHex & 0xFF;   // 字节0和1表示输出侧转速设定值，单位0.01rpm，字节0表示速度低八位
    msg.Data[1]  = (currentToHex >> 8) & 0xFF;
    msg.Data[2]  = 0;
    msg.Data[3]  = 0;
    msg.Data[4]  = 0;
    msg.Data[5]  = msg.Data[6]  = msg.Data[7]  = 0;
    int ret = CAN_SendMsg(DevHandle,CANIndex,&msg,1);
    if(ret != 1){
        return false;
    }
    return true;
}


bool CanOpenMaster::sendPositionCommand(int DevHandle,int nodeId,CAN_MSG &msg,float posCmd, float velCmd){
    float posEnlarged,velEnlarged;
    int16_t posToHex,velToHex;
    velCommandToEnlarge(posCmd,posEnlarged); //
    valueToHex(posEnlarged,posToHex);
    velInPosCmdToEnlarge(velCmd,velEnlarged);
    valueToHex(velEnlarged,velToHex);
    //CAN_MSG msg;
    msg.ID = 200|nodeId; // 报文ID
    msg.ExternFlag = 0; // 数据帧
    msg.RemoteFlag = 0; // 标准帧
    msg.DataLen=8;      // 数据长度
    msg.Data[0]  = posToHex & 0xFF;   // 字节0和1表示输出侧转速设定值，单位0.01rpm，字节0表示速度低八位
    msg.Data[1]  = (posToHex >> 8) & 0xFF;
    msg.Data[2]  =  0;
    msg.Data[3]  = velToHex  & 0xFF; // 低八位
    msg.Data[4]  = (velToHex >> 8)  & 0xFF; // 高八位
    msg.Data[5]  = msg.Data[6]  = msg.Data[7]  = 0;
    int ret = CAN_SendMsg(DevHandle,CANIndex,&msg,1);
    if(ret != 1){
        return false;
    }
    return true;
}

void CanOpenMaster::receiveDatas(int DevHandle){
    CAN_MSG msg[1000];
    //int MsgNum = CAN_GetMsg(DevHandle[0],CANIndex,msg);
    int MsgNum = CAN_GetMsgWithSize(DevHandle,CANIndex,msg,1000);
    QVector<CAN_MSG> msgVector;
    for(int i =0; i<MsgNum;i++){
        msgVector.append(msg[i]);
    }
    emit msgsReceived(msgVector);
}


