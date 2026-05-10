#include "com_pid.h"

// 单次PID计算
void com_pid_calc(PIDStruct *pid)
{
    // 计算偏差
    pid->error = pid->measure - pid->desire;

    // 计算偏差积分
    pid->integral += pid->error * PID_PERIOD;

    if(pid->last_error == 0)
    {
        pid->last_error = pid->error;
    }

    // 计算偏差微分
    pid->derivative = (pid->error - pid->last_error) / PID_PERIOD;

    // 计算PID输出
    pid->output = pid->kp * pid->error + pid->ki * pid->integral + pid->kd * pid->derivative;

    // 更新上一次偏差
    pid->last_error = pid->error;
}

// 串级PID计算
void com_pid_cascaded(PIDStruct *pid_outer, PIDStruct *pid_inner)
{
    // 先计算外环
    com_pid_calc(pid_outer);

    // 再计算内环
    pid_inner->desire = pid_outer->output;
    com_pid_calc(pid_inner);
}

