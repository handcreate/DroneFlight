#ifndef __PER_LED_H
#define __PER_LED_H

#include "main.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} LedStruct;

void per_led_on(LedStruct *led);
void per_led_off(LedStruct *led);
void per_led_toggle(LedStruct *led);

#endif /* __PER_LED_H */
