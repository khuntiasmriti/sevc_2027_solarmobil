#ifndef INC_ESP32_TELEMETRY_H_
#define INC_ESP32_TELEMETRY_H_

#include "main.h"
#include <stdint.h>

#define ESP32_DATA_SIZE 8U

void Telemetry_Transmit(uint8_t *data);

#endif
