#include "status_leds.h"

#define FAULT_BLINK_INTERVAL_MS 250  // Parpadeo de 250 ms en modo FALLA

static GPIO_TypeDef *normal_gpio_port = NULL;
static uint16_t normal_gpio_pin = 0;

static GPIO_TypeDef *fault_gpio_port = NULL;
static uint16_t fault_gpio_pin = 0;

static SystemState_t current_state = SYS_STATE_NORMAL;
static uint32_t last_blink_tick = 0;

void StatusLeds_Init(GPIO_TypeDef *norm_port, uint16_t norm_pin,
                     GPIO_TypeDef *fault_port, uint16_t fault_pin) {
    normal_gpio_port = norm_port;
    normal_gpio_pin = norm_pin;
    fault_gpio_port = fault_port;
    fault_gpio_pin = fault_pin;

    StatusLeds_SetState(SYS_STATE_NORMAL);
}

void StatusLeds_SetState(SystemState_t state) {
    if (normal_gpio_port == NULL || fault_gpio_port == NULL) return;

    current_state = state;

    if (current_state == SYS_STATE_NORMAL) {
        // Estado NORMAL: LED Verde encendido fijo, LED Rojo apagado
        HAL_GPIO_WritePin(normal_gpio_port, normal_gpio_pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(fault_gpio_port, fault_gpio_pin, GPIO_PIN_RESET);
    } else {
        // Estado FALLA: LED Verde apagado, LED Rojo inicia encendido y luego parpadea
        HAL_GPIO_WritePin(normal_gpio_port, normal_gpio_pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(fault_gpio_port, fault_gpio_pin, GPIO_PIN_SET);
        last_blink_tick = HAL_GetTick();
    }
}

SystemState_t StatusLeds_GetState(void) {
    return current_state;
}

/* Ejecución no bloqueante para el parpadeo del LED de FALLA */
void StatusLeds_Update(void) {
    if (fault_gpio_port == NULL) return;

    if (current_state == SYS_STATE_FAULT) {
        if (HAL_GetTick() - last_blink_tick >= FAULT_BLINK_INTERVAL_MS) {
            last_blink_tick = HAL_GetTick();
            HAL_GPIO_TogglePin(fault_gpio_port, fault_gpio_pin);
        }
    }
}
