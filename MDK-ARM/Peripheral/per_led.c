#include "per_led.h"

void per_led_on(LedStruct *led)
{
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_RESET);
}

void per_led_off(LedStruct *led)
{
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_SET);
}

void per_led_toggle(LedStruct *led)
{
    HAL_GPIO_TogglePin(led->port, led->pin);
}
