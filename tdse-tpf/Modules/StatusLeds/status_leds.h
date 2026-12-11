#ifndef STATUS_LEDS_H
#define STATUS_LEDS_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* Estados globales del sistema */
typedef enum {
    SYS_STATE_NORMAL = 0,
    SYS_STATE_FAULT
} SystemState_t;

/* Funciones públicas */
void StatusLeds_Init(GPIO_TypeDef *norm_port, uint16_t norm_pin,
                     GPIO_TypeDef *fault_port, uint16_t fault_pin);
void StatusLeds_SetState(SystemState_t state);
SystemState_t StatusLeds_GetState(void);
void StatusLeds_Update(void);

#endif /* STATUS_LEDS_H */
