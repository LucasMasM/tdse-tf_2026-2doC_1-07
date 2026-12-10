#ifndef SERVO_H
#define SERVO_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* Opciones de velocidad de barrido (intervalo en ms entre cada paso de 1°) */
typedef enum {
    SERVO_SPEED_SLOW = 30, // ~5.4 seg por barrido completo (0° a 180°)
    SERVO_SPEED_FAST = 10  // ~1.8 seg por barrido completo (0° a 180°)
} ServoSpeed_t;

/* Funciones públicas */
void Servo_Init(TIM_HandleTypeDef *htim, uint32_t channel);
void Servo_SetAngle(uint8_t angle);
uint8_t Servo_GetAngle(void);
void Servo_SetSpeed(ServoSpeed_t speed);
ServoSpeed_t Servo_GetSpeed(void);
void Servo_ToggleSpeed(void);
void Servo_UpdateAutoSweep(void);

#endif /* SERVO_H */
