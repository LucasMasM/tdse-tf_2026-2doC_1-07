#include "servo.h"

static TIM_HandleTypeDef *servo_htim = NULL;
static uint32_t servo_channel = TIM_CHANNEL_1;

static uint8_t current_angle = 0;
static int8_t sweep_step = 1;
static ServoSpeed_t current_speed = SERVO_SPEED_SLOW;
static uint32_t last_sweep_tick = 0;

void Servo_Init(TIM_HandleTypeDef *htim, uint32_t channel) {
    servo_htim = htim;
    servo_channel = channel;

    HAL_TIM_PWM_Start(servo_htim, servo_channel);
    Servo_SetAngle(0);
}

void Servo_SetAngle(uint8_t angle) {
    if (servo_htim == NULL) return;
    if (angle > 180) angle = 180;

    current_angle = angle;

    // Mapea 0° -> 500 us y 180° -> 2500 us (resolución del timer a 1 MHz)
    uint32_t pulse_us = 500 + ((uint32_t)angle * 2000) / 180;
    __HAL_TIM_SET_COMPARE(servo_htim, servo_channel, pulse_us);
}

uint8_t Servo_GetAngle(void) {
    return current_angle;
}

void Servo_SetSpeed(ServoSpeed_t speed) {
	/* Validación de seguridad por si la Flash tuviera un valor corrupto */
	if (speed == SERVO_SPEED_FAST || speed == SERVO_SPEED_SLOW) {
	   current_speed = speed;
	} else {
	   current_speed = SERVO_SPEED_SLOW;
	}
}

ServoSpeed_t Servo_GetSpeed(void) {
    return current_speed;
}

void Servo_ToggleSpeed(void) {
    if (current_speed == SERVO_SPEED_SLOW) {
        current_speed = SERVO_SPEED_FAST;
    } else {
        current_speed = SERVO_SPEED_SLOW;
    }
}

void Servo_UpdateAutoSweep(void) {
    if (HAL_GetTick() - last_sweep_tick >= (uint32_t)current_speed) {
        last_sweep_tick = HAL_GetTick();

        int16_t next_angle = (int16_t)current_angle + sweep_step;

        if (next_angle >= 180) {
            next_angle = 180;
            sweep_step = -1;
        } else if (next_angle <= 0) {
            next_angle = 0;
            sweep_step = 1;
        }

        Servo_SetAngle((uint8_t)next_angle);
    }
}
