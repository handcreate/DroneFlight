#ifndef __PER_MOTOR_H
#define __PER_MOTOR_H

#include "tim.h"

typedef struct {
    TIM_HandleTypeDef *htim;
    int16_t channel;
    int16_t speed;
} MotorStruct;

void per_motor_set_speed(MotorStruct *motor);

void per_motor_start(MotorStruct *motor);

#endif /* __PER_MOTOR_H */
