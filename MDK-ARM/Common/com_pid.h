#ifndef __COM_PID_H
#define __COM_PID_H

#include "main.h"

// 定义PID周期
#define PID_PERIOD 0.006 

// pid参数结构体
typedef struct
{
    float kp; // 比例系数, 值越大, 越快达到目标值, 但超调也越大
    float ki; // 积分系数, 解决稳态误差,
    float kd; // 微分系数, 解决超调, 值越大, 抑制效果越好
    float error; // 当前误差
    float desire; // 目标值
    float measure; // 测量值
    float last_error; // 上一次误差
    float integral; // 积分项
    float derivative; // 微分项
    float output; // 输出值
} PIDStruct;

// 单次PID计算
void com_pid_calc(PIDStruct *pid);

// 串级PID计算
void com_pid_cascaded(PIDStruct *pid_outer, PIDStruct *pid_inner);

#endif /* __COM_PID_H */
