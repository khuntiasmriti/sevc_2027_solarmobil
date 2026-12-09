#include "main.h"
#include "esp32_telemetry.h"

extern UART_HandleTypeDef huart3;

void Telemetry_Transmit(uint8_t *data)
{
    if (data == NULL)
    {
        return;
    }

    (void)HAL_UART_Transmit(&huart3, data, ESP32_DATA_SIZE, 100U);
}
