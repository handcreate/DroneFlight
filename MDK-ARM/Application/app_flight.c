#include "app_flight.h"
#include "com_debug.h"
#include "com_filter.h"
#include "com_imu.h"
#include "com_pid.h"
#include "per_motor.h"
#include "com_utils.h"

// 电机结构体
MotorStruct front_left_motor = { .htim = &htim3, .channel = TIM_CHANNEL_1, .speed = 0 };
MotorStruct front_right_motor = { .htim = &htim2, .channel = TIM_CHANNEL_2, .speed = 0 };
MotorStruct back_left_motor = { .htim = &htim4, .channel = TIM_CHANNEL_4, .speed = 0 };
MotorStruct back_right_motor = { .htim = &htim1, .channel = TIM_CHANNEL_3, .speed = 0 };

IMUData imu_data = {0};
EulerAngle euler_angle = {0};
IMUData imu_data_filter = {0};

extern RemoteData remote_data;
extern FlightState flight_state;

// 俯仰角PID结构体
PIDStruct pitch_pid = {.kp = -7.00, .ki = 0.00, .kd = 0.00};
// Y轴角速度PID结构体，即俯仰角的内环
PIDStruct gyro_y_pid = {.kp = 3.00, .ki = 0.00, .kd = 0.50};

// 横滚角PID结构体
PIDStruct roll_pid = {.kp = -7.00, .ki = 0.00, .kd = 0.00};
// X轴角速度PID结构体，即横滚角的内环
PIDStruct gyro_x_pid = {.kp = -3.00, .ki = 0.00, .kd = -0.50};

// 偏航角PID结构体
PIDStruct yaw_pid = {.kp = -5.00, .ki = 0.00, .kd = 0.00};
// Z轴角速度PID结构体，即偏航角的内环
PIDStruct gyro_z_pid = {.kp = 5.00, .ki = 0.00, .kd = 0.00};

void app_flight_init(void)
{
    per_mpu6050_init();

    per_motor_start(&front_left_motor);
    per_motor_start(&front_right_motor);
    per_motor_start(&back_left_motor);
    per_motor_start(&back_right_motor);
}

void app_flight_get_euler_angle(void)
{
    per_mpu6050_get_data(&imu_data);

    // 对角速度进行低通滤波
    imu_data.gyro.x = filter_LowPass(imu_data.gyro.x, imu_data_filter.gyro.x);
    imu_data.gyro.y = filter_LowPass(imu_data.gyro.y, imu_data_filter.gyro.y);
    imu_data.gyro.z = filter_LowPass(imu_data.gyro.z, imu_data_filter.gyro.z);

    imu_data_filter.gyro.x = imu_data.gyro.x;
    imu_data_filter.gyro.y = imu_data.gyro.y;
    imu_data_filter.gyro.z = imu_data.gyro.z;
    // DEBUG_PRINTF("gyro:%d,%d,%d\n", imu_data.gyro.x, imu_data.gyro.y, imu_data.gyro.z);

    // 对加速度计数据进行卡尔曼滤波
    imu_data.accel.x = filter_KalmanFilter(&kfs[0], imu_data.accel.x);
    imu_data.accel.y = filter_KalmanFilter(&kfs[1], imu_data.accel.y);
    imu_data.accel.z = filter_KalmanFilter(&kfs[2], imu_data.accel.z);
    // DEBUG_PRINTF("accel: %d, %d, %d\n", imu_data.accel.x, imu_data.accel.y, imu_data.accel.z);

    // 使用四元数法计算欧拉角
    IMU_GetEulerAngle(&imu_data, &euler_angle, 0.006);
    // DEBUG_PRINTF("euler angle: %.2f, %.2f, %.2f\n", euler_angle.yaw, euler_angle.pitch, euler_angle.roll);
}

void app_flight_pid_process(void)
{
    // 俯仰角PID控制
    // 需要赋值目标值和测量值
    // 外环的目标值即为遥控发送的值（遥控状态）或0（悬停状态）
    pitch_pid.desire = (remote_data.pit - 500) / 50.0f; // 将遥控值0-1000映射到-10~10的角度范围
    // 内环的测量值即为当前的俯仰角
    pitch_pid.measure = euler_angle.pitch;
    // 外环的测量值即为当前的角速度，注意单位要一致
    gyro_y_pid.measure = imu_data.gyro.y * 2000.0f / 32768.0f;

    // 计算PID输出
    com_pid_cascaded(&pitch_pid, &gyro_y_pid);
    // DEBUG_PRINTF("PID output:%.2f, %.2f, %.2f\n", pitch_pid.error, pitch_pid.output, gyro_y_pid.output);

    // 横滚角PID控制
    // 外环的目标值即为遥控发送的值（遥控状态）或0（悬停状态）
    roll_pid.desire = (remote_data.rol - 500) / 50.0f;
    // 内环的测量值即为当前的横滚角
    roll_pid.measure = euler_angle.roll;
    // 外环的测量值即为当前的角速度，注意单位要一致
    gyro_x_pid.measure = imu_data.gyro.x * 2000.0f / 32768.0f;

    // 计算PID输出
    com_pid_cascaded(&roll_pid, &gyro_x_pid);

    // 偏航角PID控制
    // 外环的目标值即为遥控发送的值（遥控状态）或0（悬停状态）
    yaw_pid.desire = (remote_data.yaw - 500) / 50.0f;
    // 内环的测量值即为当前的偏航角
    yaw_pid.measure = euler_angle.yaw;
    // 外环的测量值即为当前的角速度，注意单位要一致
    gyro_z_pid.measure = imu_data.gyro.z * 2000.0f / 32768.0f;

    // 计算PID输出
    com_pid_cascaded(&yaw_pid, &gyro_z_pid);
}

void app_flight_motor_control(void)
{
    switch (flight_state)
    {
    case IDLE:
        front_left_motor.speed = 0;
        front_right_motor.speed = 0;
        back_left_motor.speed = 0;
        back_right_motor.speed = 0;
        break;
    case NORMAL:
        front_left_motor.speed = remote_data.thr + gyro_y_pid.output + gyro_x_pid.output + clamp(gyro_z_pid.output, -100, 100);
        front_right_motor.speed = remote_data.thr + gyro_y_pid.output - gyro_x_pid.output - clamp(gyro_z_pid.output, -100, 100);
        back_left_motor.speed = remote_data.thr - gyro_y_pid.output + gyro_x_pid.output - clamp(gyro_z_pid.output, -100, 100);
        back_right_motor.speed = remote_data.thr - gyro_y_pid.output - gyro_x_pid.output + clamp(gyro_z_pid.output, -100, 100);
        break;
    case FIX_HEIGHT:
        break;
    case FAIL:
        break;
    
    default:
        break;
    }

    // 限制电机速度范围
    front_left_motor.speed = clamp(front_left_motor.speed, 0, 800);
    front_right_motor.speed = clamp(front_right_motor.speed, 0, 800);
    back_left_motor.speed = clamp(back_left_motor.speed, 0, 800);
    back_right_motor.speed = clamp(back_right_motor.speed, 0, 800);

    // 安全保护机制
    if(remote_data.thr < 50)
    {
        front_left_motor.speed = 0;
        front_right_motor.speed = 0;
        back_left_motor.speed = 0;
        back_right_motor.speed = 0;
    }

    // 设置电机速度
    per_motor_set_speed(&front_left_motor);
    per_motor_set_speed(&front_right_motor);
    per_motor_set_speed(&back_left_motor);
    per_motor_set_speed(&back_right_motor);
}
