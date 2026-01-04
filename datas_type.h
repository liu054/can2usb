#include <cstdint>

#ifndef DATAS_TYPE_H
#define DATAS_TYPE_H

#define CANIndex    0   //USB2XXX只支持一个通道，所以该参数必须为0

// CANopen 协议相关常量
namespace CanOpen {
    // NMT 命令
    constexpr uint8_t NMT_START_REMOTE_NODE = 0x01;
    constexpr uint8_t NMT_STOP_REMOTE_NODE  = 0x02;

    // 节点ID范围
    constexpr int MIN_NODE_ID = 1;
    constexpr int MAX_NODE_ID = 127; // CiA301 规定

    // PDO ID 定义 (基于协议文档)
    inline uint32_t rpdoId(int nodeId) { return 0x200 + nodeId; }
    inline uint32_t tpdoId(int nodeId) { return 0x180 + nodeId; }
    inline uint32_t nmtId() { return 0x000; }
}


namespace CanData {
    struct CanFrame {
        uint32_t id;
        bool isExtended = false;
        uint8_t length = 0;
        uint8_t data[8] = {0};
    };

    // 用于解析TPDO反馈的数据结构
    struct TpdoData {
        int16_t velocity; // 0.01 rpm
        int16_t position; // 0.01 deg
        int16_t current;  // 0.01 A
        uint8_t status;   // 状态字节
    };

    // 控制模式 (SDO 6060h)
    enum ControlMode : uint8_t {
        VELOCITY_MODE = 0x02,
        CURRENT_MODE  = 0x04,
        POSITION_MODE = 0x06
    };

    // RPDO 数据范围 (来自协议第13-15页)
    constexpr float MAX_VELOCITY_RPM = 5.5f; // ±5.5 rpm
    constexpr float MAX_ACCELERATION = 10.0f; // 0-10 rpm/s
    constexpr float MAX_CURRENT_A = 7.5f; // ±7.5 A
    constexpr float MAX_ANGLE_DEG = 360.0f; // 0-360°

    // 数据单位转换因子 (来自协议)
    constexpr float VELOCITY_TO_RAW = 100.0f; // 0.01 rpm per unit
    constexpr float ACCEL_TO_RAW = 100.0f;    // 0.01 rpm/s per unit
    constexpr float CURRENT_TO_RAW = 100.0f;  // 0.01 A per unit
    constexpr float ANGLE_TO_RAW = 100.0f;    // 0.01 ° per unit
}


#endif // DATAS_TYPE_H
