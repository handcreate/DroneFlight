#include "app_freertos_task.h"
#include "com_debug.h"
#include "per_tp4336.h"
#include "per_motor.h"
#include "per_led.h"
#include "com_config.h"
#include "per_SI24R1.h"

// 电机结构体
MotorStruct front_left_motor = { .htim = &htim3, .channel = TIM_CHANNEL_1, .speed = 200 };
MotorStruct front_right_motor = { .htim = &htim2, .channel = TIM_CHANNEL_2, .speed = 200 };
MotorStruct back_left_motor = { .htim = &htim4, .channel = TIM_CHANNEL_4, .speed = 200 };
MotorStruct back_right_motor = { .htim = &htim1, .channel = TIM_CHANNEL_3, .speed = 200 };

// LED结构体
LedStruct front_left_led = { .port = LED1_GPIO_Port, .pin = LED1_Pin };
LedStruct front_right_led = { .port = LED2_GPIO_Port, .pin = LED2_Pin };
LedStruct back_right_led = { .port = LED3_GPIO_Port, .pin = LED3_Pin };
LedStruct back_left_led = { .port = LED4_GPIO_Port, .pin = LED4_Pin };

// 遥控状态
RemoteState remote_state = CONNECTED;
// 飞行状态
FlightState flight_state = IDLE;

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

// LED任务
void led_task( void *args );
#define LED_TASK_STACK_SIZE 128
#define LED_TASK_PRIORITY 1
#define LED_TASK_NAME "led_task"
#define LED_TASK_PERIOD 100
TaskHandle_t led_task_handle;

// 通讯任务
void comm_task( void *args );
#define COMM_TASK_STACK_SIZE 128
#define COMM_TASK_PRIORITY 2
#define COMM_TASK_NAME "comm_task"
#define COMM_TASK_PERIOD 6
TaskHandle_t comm_task_handle;

void app_freertos_start(void)
{
    // 创建测试任务
    xTaskCreate(test_task, 
        TEST_TASK_NAME, 
        TEST_TASK_STACK_SIZE, 
        NULL, 
        TEST_TASK_PRIORITY, 
        &test_task_handle);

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

    // 创建LED任务
    xTaskCreate(led_task, 
        LED_TASK_NAME, 
        LED_TASK_STACK_SIZE, 
        NULL, 
        LED_TASK_PRIORITY, 
        &led_task_handle);
    
    // 创建通讯任务
    xTaskCreate(comm_task, 
        COMM_TASK_NAME, 
        COMM_TASK_STACK_SIZE, 
        NULL, 
        COMM_TASK_PRIORITY, 
        &comm_task_handle);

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
        // per_motor_start(&back_left_motor);
        // per_motor_start(&back_right_motor);
        
        vTaskDelayUntil(&xLastWakeTime, FLIGHT_TASK_PERIOD);
    }
}

void led_task( void *args )
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint8_t count = 0;
    while (1)
    {
        count++;
        // 遥控器连接状态
        if(remote_state == CONNECTED)
        {
            // 前两个灯亮
            per_led_on(&front_left_led);
            per_led_on(&front_right_led);
        }
        else
        {
            // 前两个灯灭
            per_led_off(&front_left_led);
            per_led_off(&front_right_led);
        }

        // 飞行状态
        if(flight_state == IDLE)
        {
            // 后两个灯慢闪，间隔500ms
            if(count % 5 == 0)
            {
                per_led_toggle(&back_left_led);
                per_led_toggle(&back_right_led);
            }
        }
        else if(flight_state == NORMAL)
        {
            // 后两个灯快闪，间隔200ms
            if(count % 2 == 0)
            {
                per_led_toggle(&back_left_led);
                per_led_toggle(&back_right_led);
            }
        }
        else if(flight_state == FIX_HEIGHT)
        {
            // 后两个灯亮
            per_led_on(&back_left_led);
            per_led_on(&back_right_led);
        }
        else if(flight_state == FAIL)
        {
            // 后两个灯灭
            per_led_off(&back_left_led);
            per_led_off(&back_right_led);
        }

        // 为了避免计数器溢出，当计数器达到10时，重置为0
        if(count == 10)
        {
            count = 0;
        }

        vTaskDelayUntil(&xLastWakeTime, LED_TASK_PERIOD);
    }
}

uint8_t comm_buffer[TX_PLOAD_WIDTH] = {0};

void comm_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        uint8_t res = per_SI24R1_RxPacket(comm_buffer);
        if(res == 0)
        {
            // DEBUG_PRINTF("RECEIVE: %s\r\n", comm_buffer);
            printf("RECEIVE: %s\r\n", comm_buffer);
        }

        vTaskDelayUntil(&xLastWakeTime, COMM_TASK_PERIOD);
    }

    // TickType_t xLastWakeTime = xTaskGetTickCount();
    // while (1)
    // {
    //     comm_buffer[0] = 'H';
    //     comm_buffer[1] = 'E';
    //     comm_buffer[2] = 'L';
    //     comm_buffer[3] = 'L';
    //     comm_buffer[4] = 'O';
        
    //     per_SI24R1_TX_Mode();
    //     uint8_t res = per_SI24R1_TxPacket(comm_buffer);
    //     DEBUG_PRINTF("SEND: %s\r\n", res == 0 ? "SUCCESS" : "FAILED");
    //     per_SI24R1_RX_Mode();

    //     // res = per_SI24R1_RxPacket(comm_buffer);
    //     // DEBUG_PRINTF("RECEIVE: %s\r\n", res == 0 ? "SUCCESS" : "FAILED");

    //     vTaskDelayUntil(&xLastWakeTime, COMM_TASK_PERIOD);
    // }
}
