#include "per_mpu6050.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdlib.h"

// 记录IMU的偏移量
IMUData imu_offset = {0};

void per_mpu6060_write_reg(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR_WRITE, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 1000);
}

void per_mpu6060_read_reg(uint8_t reg, uint8_t *data)
{
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR_READ, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

void per_mpu6050_calibrate(void)
{
    AccelStruct last_accel = {0};
    IMUData imu_data = {0};
    uint16_t count = 0;
    uint16_t max_diff = 400;

    int32_t accel_x_sum = 0;
    int32_t accel_y_sum = 0;
    int32_t accel_z_sum = 0;
    int32_t gyro_x_sum = 0;
    int32_t gyro_y_sum = 0;
    int32_t gyro_z_sum = 0;

    per_mpu6050_get_data(&imu_data);
    last_accel = imu_data.accel;
    
    while (count < 100)
    {
        per_mpu6050_get_data(&imu_data);

        // 如果加速度计的值变化过大，说明飞机还未稳定，则重新开始计数
        if(abs(last_accel.x - imu_data.accel.x) > max_diff 
            || abs(last_accel.y - imu_data.accel.y) > max_diff 
            || abs(last_accel.z - imu_data.accel.z) > max_diff)
        {
            count = 0;
            accel_x_sum = 0;
            accel_y_sum = 0;
            accel_z_sum = 0;
            gyro_x_sum = 0;
            gyro_y_sum = 0;
            gyro_z_sum = 0;
        }
        else
        {
            count++;

            accel_x_sum += imu_data.accel.x;
            accel_y_sum += imu_data.accel.y;
            accel_z_sum += imu_data.accel.z - 16384;
            gyro_x_sum += imu_data.gyro.x;
            gyro_y_sum += imu_data.gyro.y;
            gyro_z_sum += imu_data.gyro.z;
        }
        last_accel = imu_data.accel;
        vTaskDelay(6);
    }
    
    imu_offset.accel.x = accel_x_sum / count;
    imu_offset.accel.y = accel_y_sum / count;
    imu_offset.accel.z = accel_z_sum / count;
    imu_offset.gyro.x = gyro_x_sum / count;
    imu_offset.gyro.y = gyro_y_sum / count;
    imu_offset.gyro.z = gyro_z_sum / count;
}

void per_mpu6050_init(void)
{
    // 重启芯片，复位寄存器
    per_mpu6060_write_reg(MPU6050_RA_PWR_MGMT_1, 0x80);
    // 通过检测是否进入低功耗模式来确认是否复位完成
    uint8_t data = 0;
    while (data != 0x40)
    {
        per_mpu6060_read_reg(MPU6050_RA_PWR_MGMT_1, &data);
    }
    // 从低功耗模式切换到正常模式
    per_mpu6060_write_reg(MPU6050_RA_PWR_MGMT_1, 0x00);

    // 设置陀螺仪的满量程范围：±2000°/s
    per_mpu6060_write_reg(MPU6050_RA_GYRO_CONFIG, 3 << 3);
    // 设置加速度计的满量程范围：±2g
    per_mpu6060_write_reg(MPU6050_RA_ACCEL_CONFIG, 0x00);
    // 设置采样频率：500Hz
    per_mpu6060_write_reg(MPU6050_RA_SMPLRT_DIV, 0x01);

    // 关闭中断使能
    per_mpu6060_write_reg(MPU6050_RA_INT_ENABLE, 0x00);

    // 设置用户控制寄存器，关闭I2C主模式和FIFO模式
    per_mpu6060_write_reg(MPU6050_RA_USER_CTRL, 0x00);

    // 设置低通滤波器的截止频率：184Hz
    per_mpu6060_write_reg(MPU6050_RA_CONFIG, 0x01);

    // 配置使用系统时钟（PLL）
    per_mpu6060_write_reg(MPU6050_RA_PWR_MGMT_1, 0x01);

    // 使能加速度计和陀螺仪
    per_mpu6060_write_reg(MPU6050_RA_PWR_MGMT_2, 0x00);

    // 进行零偏校准
    per_mpu6050_calibrate();
}

// void per_mpu6050_get_gyro(GyroStruct *gyro)
// {
//     uint8_t hi, lo;
//     per_mpu6060_read_reg(MPU6050_RA_GYRO_XOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_GYRO_XOUT_L, &lo);
//     gyro->x = (hi << 8) | lo;
//     gyro->x -= imu_offset.gyro.x;

//     per_mpu6060_read_reg(MPU6050_RA_GYRO_YOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_GYRO_YOUT_L, &lo);
//     gyro->y = (hi << 8) | lo;
//     gyro->y -= imu_offset.gyro.y;

//     per_mpu6060_read_reg(MPU6050_RA_GYRO_ZOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_GYRO_ZOUT_L, &lo);
//     gyro->z = (hi << 8) | lo;
//     gyro->z -= imu_offset.gyro.z;
// }

// void per_mpu6050_get_accel(AccelStruct *accel)
// {
//     uint8_t hi, lo;
//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_XOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_XOUT_L, &lo);
//     accel->x = (hi << 8) | lo;
//     accel->x -= imu_offset.accel.x;

//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_YOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_YOUT_L, &lo);
//     accel->y = (hi << 8) | lo;
//     accel->y -= imu_offset.accel.y;

//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_ZOUT_H, &hi);
//     per_mpu6060_read_reg(MPU6050_RA_ACCEL_ZOUT_L, &lo);
//     accel->z = (hi << 8) | lo;
//     accel->z -= imu_offset.accel.z;
// }

// void per_mpu6050_get_data(IMUData *data)
// {
//     per_mpu6050_get_accel(&data->accel);
//     per_mpu6050_get_gyro(&data->gyro);
// }

// 一次性 burst read，避免多次读取带来的新旧数据不一致
void per_mpu6050_get_data(IMUData *data)
{
    uint8_t buf[14];

    HAL_I2C_Mem_Read(&hi2c1,
        MPU6050_ADDR_READ,
        MPU6050_RA_ACCEL_XOUT_H,
        I2C_MEMADD_SIZE_8BIT,
        buf,
        14,
        1000);

    data->accel.x = (buf[0] << 8) | buf[1];
    data->accel.y = (buf[2] << 8) | buf[3];
    data->accel.z = (buf[4] << 8) | buf[5];

    data->gyro.x  = (buf[8] << 8) | buf[9];
    data->gyro.y  = (buf[10] << 8) | buf[11];
    data->gyro.z  = (buf[12] << 8) | buf[13];

    // offset
    data->accel.x -= imu_offset.accel.x;
    data->accel.y -= imu_offset.accel.y;
    data->accel.z -= imu_offset.accel.z;

    data->gyro.x -= imu_offset.gyro.x;
    data->gyro.y -= imu_offset.gyro.y;
    data->gyro.z -= imu_offset.gyro.z;
}
