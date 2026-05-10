#include "per_motor.h"
#include "com_debug.h"

void per_motor_set_speed(MotorStruct *motor)
{
    if(motor->speed > 1000)
    {
        DEBUG_PRINTF("speed is too high!\n");
        return;
    }
    
    __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, motor->speed);
}

void per_motor_start(MotorStruct *motor)
{
    __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, 0);
    HAL_TIM_PWM_Start(motor->htim, motor->channel);
}
