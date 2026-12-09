#ifndef BMS_G4_CAN_H
#define BMS_G4_CAN_H

#include "main.h"

typedef struct
{
    uint32_t id;
    uint32_t data_length;
    uint8_t data[8];
    uint32_t rx_count;
    uint8_t valid;
} G4CanData_t;

void G4_ProcessFrame(const FDCAN_RxHeaderTypeDef *header,
                     const uint8_t *data);

const G4CanData_t* G4_GetData(void);

#endif /* G4_CONTROLLER_H */
