#ifndef __APP_FLIGHT_H__
#define __APP_FLIGHT_H__

#include "per_mpu6050.h"

void app_flight_init(void);

void app_flight_get_euler_angle(void);

void app_flight_pid_process(void);

void app_flight_motor_control(void);

#endif
