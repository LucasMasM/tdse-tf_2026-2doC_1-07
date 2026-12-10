#ifndef INC_FLASH_STORAGE_H_
#define INC_FLASH_STORAGE_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Última página de la Flash de 128KB (Página 127) */
#define FLASH_STORAGE_PAGE_ADDR   0x0801FC00U
#define FLASH_MAGIC_NUMBER        0xA55A1234U

/* Estructura alineada a 32 bits (múltiplo de 4 bytes) */
typedef struct {
    uint32_t magic;             // Identificador de datos válidos
    uint16_t dist_threshold_cm; // Umbral de distancia de alarma (ej. 30 cm)
    uint16_t servo_speed_ms;    // Velocidad del servo en ms (30 = Lenta, 10 = Rapida)
    uint16_t joy_speed_ms;      // Velocidad modo MANUAL: 40 (Lenta) o 20 (Rápida)
    uint16_t alarm_count;       // Historial o contador de detecciones
    uint8_t  manual_mode;       // 1 = Modo Manual (default primer uso) | 0 = Modo Automático
    uint16_t reserved;          // Relleno (padding) para alinear a 32 bits
} system_config_t;

void FlashStorage_Init(system_config_t *config);
bool FlashStorage_Save(const system_config_t *config);
void FlashStorage_Load(system_config_t *config);

#endif /* INC_FLASH_STORAGE_H_ */
