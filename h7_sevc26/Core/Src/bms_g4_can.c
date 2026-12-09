#include "bms_g4_can.h"
#include <string.h>

#define G4_CAN_ID  0x123U

static volatile G4CanData_t g4_can = {0};

void G4_ProcessFrame(const FDCAN_RxHeaderTypeDef *header,
                     const uint8_t *data)
{
    if ((header == NULL) || (data == NULL))
    {
        return;
    }

    /* Accept only the G4's standard CAN frame */
    if ((header->IdType != FDCAN_STANDARD_ID) ||
        (header->Identifier != G4_CAN_ID))
    {
        return;
    }

    g4_can.id = header->Identifier;
    g4_can.data_length = header->DataLength;

    memcpy((void *)g4_can.data, data, 8U);

    g4_can.rx_count++;
    g4_can.valid = 1U;
}

const G4CanData_t* G4_GetData(void)
{
    return (const G4CanData_t *)&g4_can;
}
