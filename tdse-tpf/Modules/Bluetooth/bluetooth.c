#include "bluetooth.h"
#include <stdio.h>
#include <string.h>

static UART_HandleTypeDef *bt_huart = NULL;
static uint8_t rx_byte = 0;
static volatile BtCommand_t pending_cmd = BT_CMD_NONE;
static char tx_buffer[160];

void Bluetooth_Init(UART_HandleTypeDef *huart) {
    bt_huart = huart;
    if (bt_huart != NULL) {
        // Inicia recepción por interrupción de 1 byte a la vez
        HAL_UART_Receive_IT(bt_huart, &rx_byte, 1);
    }
}

BtCommand_t Bluetooth_GetCommand(void) {
    BtCommand_t cmd = pending_cmd;
    pending_cmd = BT_CMD_NONE;
    return cmd;
}

void Bluetooth_SendTelemetry(float distance_cm, uint8_t angle_deg, bool manual_mode, bool fast_speed, float threshold_cm) {
    if (bt_huart == NULL) return;

    // Solo transmite si el periférico no está ocupado en una transmisión previa
    if (bt_huart->gState == HAL_UART_STATE_READY) {
        int dist_int = (int)distance_cm;
        int dist_dec = (int)((distance_cm - dist_int) * 10);
        if (dist_dec < 0) dist_dec = 0;

        int len = snprintf(tx_buffer, sizeof(tx_buffer),
            "Modo: %s | Vel: %s\r\n"
            "Angulo: %u deg | Umbral: %d cm\r\n"
            "Distancia: %d.%d cm\r\n"
            "------------------------\r\n",
            manual_mode ? "MANUAL" : "AUTO",
            fast_speed  ? "RAPIDA" : "LENTA",
            angle_deg,
            (int)threshold_cm,
            dist_int, dist_dec);

        if (len > 0) {
            HAL_UART_Transmit_IT(bt_huart, (uint8_t *)tx_buffer, (uint16_t)len);
        }
    }
}

void Bluetooth_SendHelpMenu(void) {
    if (bt_huart == NULL) return;

    if (bt_huart->gState == HAL_UART_STATE_READY) {
        int len = snprintf(tx_buffer, sizeof(tx_buffer),
            "=== MENU RADAR ===\r\n"
            "[M] Cambiar Modo (Auto/Manual)\r\n"
            "[V] Cambiar Velocidad (Lenta/Rapida)\r\n"
            "[+] Subir Umbral (+5cm) | [-] Bajar (-5cm)\r\n");

        if (len > 0) {
            HAL_UART_Transmit_IT(bt_huart, (uint8_t *)tx_buffer, (uint16_t)len);
        }
    }
}

/* Callback de interrupción de recepción UART */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (bt_huart != NULL && huart->Instance == bt_huart->Instance) {
        switch (rx_byte) {
            case 'M': case 'm': pending_cmd = BT_CMD_TOGGLE_MODE;  break;
            case 'V': case 'v': pending_cmd = BT_CMD_TOGGLE_SPEED; break;
            case '+':           pending_cmd = BT_CMD_THRESH_UP;    break;
            case '-':           pending_cmd = BT_CMD_THRESH_DOWN;  break;
            case '?': case 'H': case 'h': pending_cmd = BT_CMD_HELP; break;
            default: break; // Ignora saltos de línea \r o \n
        }
        // Rearma la recepción por interrupción para el siguiente carácter
        HAL_UART_Receive_IT(bt_huart, &rx_byte, 1);
    }
}
