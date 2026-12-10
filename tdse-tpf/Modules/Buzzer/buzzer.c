#include "buzzer.h"

static TIM_HandleTypeDef *buzzer_htim = NULL;
static uint32_t buzzer_channel = TIM_CHANNEL_1;

void Buzzer_Init(TIM_HandleTypeDef *htim, uint32_t channel) {
    buzzer_htim = htim;
    buzzer_channel = channel;

    HAL_TIM_PWM_Start(buzzer_htim, buzzer_channel);
    Buzzer_Off();
}

void Buzzer_SetFrequency(uint16_t freq_hz) {
    if (buzzer_htim == NULL) return;

    if (freq_hz == 0) {
        Buzzer_Off();
        return;
    }

    // Base de tiempo de 1 MHz (1 us por tick) -> ARR = (1,000,000 / freq) - 1
    uint32_t new_arr = (1000000 / freq_hz) - 1;

    __HAL_TIM_SET_AUTORELOAD(buzzer_htim, new_arr);
    __HAL_TIM_SET_COMPARE(buzzer_htim, buzzer_channel, new_arr / 2); // 50% Duty Cycle
}

void Buzzer_Off(void) {
    if (buzzer_htim == NULL) return;
    __HAL_TIM_SET_COMPARE(buzzer_htim, buzzer_channel, 0);
}

void Buzzer_UpdateByDistance(float distance_cm, float threshold_cm) {
    if (distance_cm > 0.0f && distance_cm <= threshold_cm) {
        // Mapeo proporcional: cerca de threshold_cm -> 400 Hz | cerca de 0 cm -> 2500 Hz
        uint16_t freq = 2500 - (uint16_t)((distance_cm / threshold_cm) * 2100.0f);
        Buzzer_SetFrequency(freq);
    } else {
        Buzzer_Off();
    }
}
