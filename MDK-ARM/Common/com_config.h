#ifndef __COM_CONFIG_H__
#define __COM_CONFIG_H__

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

typedef struct
{
    int16_t thr;
    int16_t yaw;
    int16_t pit;
    int16_t rol;
    uint8_t shutdown; // 关机
    uint8_t fix_height; // 定高
} RemoteData;

#endif /* __COM_CONFIG_H__ */
