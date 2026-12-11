#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Comandos recibidos desde el menú móvil */
typedef enum {
    BT_CMD_NONE = 0,
    BT_CMD_TOGGLE_MODE,     // 'M': Alterna Automático / Manual
    BT_CMD_TOGGLE_SPEED,    // 'V': Alterna Velocidad Lenta / Rápida
    BT_CMD_THRESH_UP,       // '+': Sube umbral de alerta +5 cm
    BT_CMD_THRESH_DOWN,     // '-': Baja umbral de alerta -5 cm
    BT_CMD_HELP             // '?': Envía lista de comandos disponibles
} BtCommand_t;

/* Funciones públicas */
void Bluetooth_Init(UART_HandleTypeDef *huart);
BtCommand_t Bluetooth_GetCommand(void);
void Bluetooth_SendTelemetry(float distance_cm, uint8_t angle_deg, bool manual_mode, bool fast_speed, float threshold_cm);
void Bluetooth_SendHelpMenu(void);

#endif /* BLUETOOTH_H */
