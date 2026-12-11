#include "flash_storage.h"
#include <string.h>

void FlashStorage_Init(system_config_t *config)
{
    FlashStorage_Load(config);

    /* Si la Flash está vacía o corrupta, cargar valores por defecto y guardar */
    if (config->magic != FLASH_MAGIC_NUMBER)
    {
        config->magic = FLASH_MAGIC_NUMBER;
        config->dist_threshold_cm = 30;  // Valor por defecto: 30 cm
        config->servo_speed_ms = 30;      // Velocidad por defecto: SERVO_SPEED_SLOW (30 ms)
        config->joy_speed_ms = 40;       // Velocidad MANUAL por defecto: Lenta (40 ms)
        config->alarm_count = 0;
        config->manual_mode = 1;         // Primer uso: inicia en Modo Manual
        config->reserved = 0;

        FlashStorage_Save(config);
    }
}

void FlashStorage_Load(system_config_t *config)
{
    /* Lectura directa mapeada en memoria (muy rápida, sin bloqueo) */
    const system_config_t *flash_ptr = (const system_config_t *)FLASH_STORAGE_PAGE_ADDR;
    memcpy(config, flash_ptr, sizeof(system_config_t));
}

bool FlashStorage_Save(const system_config_t *config)
{
    HAL_StatusTypeDef status;
    FLASH_EraseInitTypeDef eraseInitStruct;
    uint32_t pageError = 0;

    /* 1. Desbloquear el controlador de Flash */
    HAL_FLASH_Unlock();

    /* 2. Configurar y ejecutar el borrado de la página 127 */
    eraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    eraseInitStruct.PageAddress = FLASH_STORAGE_PAGE_ADDR;
    eraseInitStruct.NbPages     = 1;

    status = HAL_FLASHEx_Erase(&eraseInitStruct, &pageError);
    if (status != HAL_OK)
    {
        HAL_FLASH_Lock();
        return false;
    }

    /* 3. Escribir la estructura en bloques de 32 bits (Word) */
    uint32_t *data_ptr = (uint32_t *)config;
    uint32_t num_words = sizeof(system_config_t) / 4;

    for (uint32_t i = 0; i < num_words; i++)
    {
        uint32_t addr = FLASH_STORAGE_PAGE_ADDR + (i * 4);
        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, data_ptr[i]);
        if (status != HAL_OK)
        {
            HAL_FLASH_Lock();
            return false;
        }
    }

    /* 4. Volver a bloquear la Flash por seguridad */
    HAL_FLASH_Lock();
    return true;
}
