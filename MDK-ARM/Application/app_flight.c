#include "app_flight.h"
#include "com_debug.h"
#include "com_filter.h"
#include "com_imu.h"

IMUData imu_data = {0};
EulerAngle euler_angle = {0};
IMUData imu_data_filter = {0};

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
    DEBUG_PRINTF("euler angle: %.2f, %.2f, %.2f\n", euler_angle.yaw, euler_angle.pitch, euler_angle.roll);
}
