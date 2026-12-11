#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

#define ULTRASONIC_FILTER_SIZE 5
#define US_TO_CM_FACTOR        58.3f

void Ultrasonic_Init(TIM_HandleTypeDef *htim);
void Ultrasonic_Trigger(void);
void Ultrasonic_InputCapture_Callback(TIM_HandleTypeDef *htim);
float Ultrasonic_GetDistance_cm(void);
uint8_t Ultrasonic_IsDataReady(void);

#endif /* ULTRASONIC_H */
