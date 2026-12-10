#include "ultrasonic.h"

static TIM_HandleTypeDef *htim_ultrasonic;

static uint32_t ic_val1 = 0;
static uint32_t ic_val2 = 0;
static uint32_t echo_time_us = 0;
static uint8_t is_first_captured = 0;
static uint8_t data_ready = 0;

/* Buffer para filtro de promedio móvil */
static float filter_buffer[ULTRASONIC_FILTER_SIZE] = {0};
static uint8_t filter_index = 0;
static float filtered_distance = 0.0f;

void Ultrasonic_Init(TIM_HandleTypeDef *htim) {
    htim_ultrasonic = htim;

        // Configuración forzada de PB6 (TRIG) como Salida Digital Push-Pull
        __HAL_RCC_GPIOB_CLK_ENABLE();
        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Pin = GPIO_PIN_6;
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // Iniciar Timer 4 Canal 2 en modo Input Capture con Interrupción
    HAL_TIM_IC_Start_IT(htim_ultrasonic, TIM_CHANNEL_2);
}

void Ultrasonic_Trigger(void) {
    // Generación del pulso Trigger no bloqueante de 10us en PB6
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);

    // Micro-delay de 10us utilizando el contador de un Timer
    uint32_t start_tick = __HAL_TIM_GET_COUNTER(htim_ultrasonic);
    while ((__HAL_TIM_GET_COUNTER(htim_ultrasonic) - start_tick) < 10);

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
}

/* Callback oficial de captura de la librería HAL */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM4 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2) {
        if (is_first_captured == 0) {
            // Flanco ascendente: tomar marca de tiempo inicial
            ic_val1 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
            is_first_captured = 1;
            __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_FALLING);
        }
        else if (is_first_captured == 1) {
            // Flanco descendente: tomar marca de tiempo final
            ic_val2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);

            if (ic_val2 >= ic_val1) {
                echo_time_us = ic_val2 - ic_val1;
            } else {
                echo_time_us = (__HAL_TIM_GET_AUTORELOAD(htim) - ic_val1) + ic_val2;
            }

            float raw_distance = (float)echo_time_us / US_TO_CM_FACTOR;

            filter_buffer[filter_index] = raw_distance;
            filter_index = (filter_index + 1) % ULTRASONIC_FILTER_SIZE;

            float sum = 0.0f;
            for (uint8_t i = 0; i < ULTRASONIC_FILTER_SIZE; i++) {
                sum += filter_buffer[i];
            }
            filtered_distance = sum / ULTRASONIC_FILTER_SIZE;

            __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_RISING);
            is_first_captured = 0;
            data_ready = 1;
        }
    }
}

float Ultrasonic_GetDistance_cm(void) {
    data_ready = 0;
    return filtered_distance;
}

uint8_t Ultrasonic_IsDataReady(void) {
    return data_ready;
}
