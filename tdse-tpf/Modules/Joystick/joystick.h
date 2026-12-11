#ifndef JOYSTICK_H
#define JOYSTICK_H

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Opciones de velocidad en modo manual (intervalo en ms entre pasos de 1°) */
typedef enum {
    JOY_SPEED_SLOW = 40, // ~7.2 seg para 180° (ajuste fino)
    JOY_SPEED_FAST = 20  // ~3.6 seg para 180° (desplazamiento ágil)
} JoystickSpeed_t;

/* Funciones públicas */
void Joystick_Init(ADC_HandleTypeDef *hadc);
void Joystick_TriggerRead(void);
bool Joystick_IsDataReady(void);
uint16_t Joystick_GetFilteredRaw(void);
uint8_t Joystick_UpdateAngle(uint8_t current_angle);

void Joystick_SetSpeed(JoystickSpeed_t speed);
JoystickSpeed_t Joystick_GetSpeed(void);
void Joystick_ToggleSpeed(void);

#endif /* JOYSTICK_H */
