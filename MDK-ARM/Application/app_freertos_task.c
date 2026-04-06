#include "app_freertos_task.h"
#include "com_debug.h"
#include "per_tp4336.h"
#include "per_motor.h"

MotorStruct front_left_motor = { .htim = &htim3, .channel = TIM_CHANNEL_1, .speed = 200 };
MotorStruct front_right_motor = { .htim = &htim2, .channel = TIM_CHANNEL_2, .speed = 200 };
MotorStruct back_left_motor = { .htim = &htim4, .channel = TIM_CHANNEL_4, .speed = 200 };
MotorStruct back_right_motor = { .htim = &htim1, .channel = TIM_CHANNEL_3, .speed = 200 };

// 测试任务
void test_task( void *args );
#define TEST_TASK_STACK_SIZE 128
#define TEST_TASK_PRIORITY 1
#define TEST_TASK_NAME "test_task"
#define TEST_TASK_PERIOD 1000
TaskHandle_t test_task_handle;

// 电源启动任务，避免电源自动关闭
void power_task( void *args );
#define POWER_TASK_STACK_SIZE 128
#define POWER_TASK_PRIORITY 4
#define POWER_TASK_NAME "power_task"
#define POWER_TASK_PERIOD 10000
TaskHandle_t power_task_handle;

// 飞行任务
void flight_task( void *args );
#define FLIGHT_TASK_STACK_SIZE 128
#define FLIGHT_TASK_PRIORITY 3
#define FLIGHT_TASK_NAME "flight_task"
#define FLIGHT_TASK_PERIOD 6
TaskHandle_t flight_task_handle;

void app_freertos_start(void)
{
    // 创建测试任务
    // xTaskCreate(test_task, 
    //     TEST_TASK_NAME, 
    //     TEST_TASK_STACK_SIZE, 
    //     NULL, 
    //     TEST_TASK_PRIORITY, 
    //     &test_task_handle);

    // 创建电源启动任务
    xTaskCreate(power_task, 
        POWER_TASK_NAME, 
        POWER_TASK_STACK_SIZE, 
        NULL, 
        POWER_TASK_PRIORITY, 
        &power_task_handle);

    // 创建飞行任务
    xTaskCreate(flight_task, 
        FLIGHT_TASK_NAME, 
        FLIGHT_TASK_STACK_SIZE, 
        NULL, 
        FLIGHT_TASK_PRIORITY, 
        &flight_task_handle);

    vTaskStartScheduler();
}

void test_task( void *args )
{
    while (1)
    {
        DEBUG_PRINTF("test_task running\n");
        vTaskDelay(TEST_TASK_PERIOD);
    }
}

void power_task( void *args )
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        vTaskDelayUntil(&xLastWakeTime, POWER_TASK_PERIOD);
        per_tp4336_start();
    }
}

void flight_task( void *args )
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        // 设置电机速度

        // 启动电机
        // per_motor_start(&front_left_motor);
        // per_motor_start(&front_right_motor);
        // back_left_motor.speed = 300;
        // per_motor_start(&back_left_motor);
        // per_motor_start(&back_right_motor);
        
        vTaskDelayUntil(&xLastWakeTime, FLIGHT_TASK_PERIOD);
    }
}
