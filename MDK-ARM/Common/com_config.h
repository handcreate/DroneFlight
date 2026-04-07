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

#endif /* __COM_CONFIG_H__ */
