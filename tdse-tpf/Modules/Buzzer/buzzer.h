#ifndef BUZZER_H
#define BUZZER_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* Funciones públicas */
void Buzzer_Init(TIM_HandleTypeDef *htim, uint32_t channel);
void Buzzer_SetFrequency(uint16_t freq_hz);
void Buzzer_Off(void);
void Buzzer_UpdateByDistance(float distance_cm, float threshold_cm);

#endif /* BUZZER_H */
