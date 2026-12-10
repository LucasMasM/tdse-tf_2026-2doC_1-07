#include "joystick.h"

#define JOYSTICK_FILTER_SAMPLES 8  // Tamaño de ventana del filtro de promedio móvil

/* Configuración de zona muerta y velocidad en modo manual */
#define JOY_CENTER_RAW      2048  // Punto medio teórico (12 bits: 0..4095)
#define JOY_DEADZONE        350   // Margen de reposo (entre 1698 y 2398 no se mueve)
#define JOY_MAX_STEP_DEG    1     // Grados máximos por actualización (1° = movimiento suave y lento)

static ADC_HandleTypeDef *joy_hadc = NULL;
static uint16_t sample_buffer[JOYSTICK_FILTER_SAMPLES] = {0};
static uint8_t sample_index = 0;
static uint8_t sample_count = 0;
static volatile bool conversion_ready = false;
static JoystickSpeed_t current_joy_speed = JOY_SPEED_SLOW;

void Joystick_Init(ADC_HandleTypeDef *hadc) {
    joy_hadc = hadc;

    // Calibración interna del ADC del STM32F1 para mayor precisión
    if (joy_hadc != NULL) {
        HAL_ADCEx_Calibration_Start(joy_hadc);
    }
}

void Joystick_TriggerRead(void) {
    if (joy_hadc != NULL) {
        HAL_ADC_Start_IT(joy_hadc);
    }
}

bool Joystick_IsDataReady(void) {
    if (conversion_ready) {
        conversion_ready = false;
        return true;
    }
    return false;
}

uint16_t Joystick_GetFilteredRaw(void) {
    if (sample_count == 0) return JOY_CENTER_RAW;

    uint32_t sum = 0;
    for (uint8_t i = 0; i < sample_count; i++) {
        sum += sample_buffer[i];
    }
    return (uint16_t)(sum / sample_count);
}

uint8_t Joystick_UpdateAngle(uint8_t current_angle) {
    uint16_t raw = Joystick_GetFilteredRaw();
    int16_t delta = (int16_t)raw - JOY_CENTER_RAW;

    // 1. Si el joystick está dentro de la zona muerta (suelto), mantiene el ángulo actual
        if (delta > -JOY_DEADZONE && delta < JOY_DEADZONE) {
            return current_angle;
        }

    int16_t new_angle = (int16_t)current_angle;

    // 2. Mueve 1° en el sentido correspondiente (invierte '+' y '-' si gira al revés)
        if (delta >= JOY_DEADZONE) {
            new_angle -= JOY_MAX_STEP_DEG;
        } else if (delta <= -JOY_DEADZONE) {
            new_angle += JOY_MAX_STEP_DEG;
        }

    // 3. Limita el recorrido físico entre 0° y 180°
        if (new_angle > 180) new_angle = 180;
        if (new_angle < 0)   new_angle = 0;

        return (uint8_t)new_angle;
}

/* Callback de interrupción de fin de conversión ADC */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
    if (joy_hadc != NULL && hadc->Instance == joy_hadc->Instance) {
        uint16_t new_val = (uint16_t)HAL_ADC_GetValue(joy_hadc);

        sample_buffer[sample_index] = new_val;
        sample_index = (sample_index + 1) % JOYSTICK_FILTER_SAMPLES;
        if (sample_count < JOYSTICK_FILTER_SAMPLES) {
            sample_count++;
        }

        conversion_ready = true;
    }
}

void Joystick_SetSpeed(JoystickSpeed_t speed) {
    if (speed == JOY_SPEED_FAST || speed == JOY_SPEED_SLOW) {
        current_joy_speed = speed;
    } else {
        current_joy_speed = JOY_SPEED_SLOW;
    }
}

JoystickSpeed_t Joystick_GetSpeed(void) {
    return current_joy_speed;
}

void Joystick_ToggleSpeed(void) {
    if (current_joy_speed == JOY_SPEED_SLOW) {
        current_joy_speed = JOY_SPEED_FAST;
    } else {
        current_joy_speed = JOY_SPEED_SLOW;
    }
}
