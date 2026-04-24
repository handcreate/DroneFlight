#ifndef __COM_CONFIG_H__
#define __COM_CONFIG_H__

#include "main.h"

// 遥控状态定义
typedef enum
{
    CONNECTED,
    DISCONNECTED
} RemoteState;

// 飞行状态定义
typedef enum
{
    IDLE = 0,
    NORMAL,
    FIX_HEIGHT,
    FAIL
} FlightState;

// 油门状态定义
typedef enum
{
    FREE = 0,
    MAX,
    LEAVE_MAX,
    MIN,
    UNLOCK,
} ThrottleState;

// 遥控数据结构体
typedef struct
{
    int16_t thr;
    int16_t yaw;
    int16_t pit;
    int16_t rol;
    uint8_t shutdown; // 关机
    uint8_t fix_height; // 定高
} RemoteData;

// 加速度数据
typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;
} AccelStruct;
// 陀螺仪数据
typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;
} GyroStruct;
// 陀螺仪和加速度数据
typedef struct
{
    AccelStruct accel;
    GyroStruct gyro;
} IMUData;

// 欧拉角数据
typedef struct
{
    float yaw;
    float pitch;
    float roll;
} EulerAngle;

#endif /* __COM_CONFIG_H__ */
