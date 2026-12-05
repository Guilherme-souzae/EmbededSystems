
#include "DAVE.h"
#include "BlowerTest.h"

void runBlowerTest(void const *arg)
{
    static uint8_t simBlowerSpeedCmd;
    static uint8_t simRightTempCmd;
    static uint8_t simLeftTempCmd;

    int32_t CANstatus;

    uint8_t can_data_arr[8] =
    {
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    while (1)
    {
        /* Set the CAN message data */

        can_data_arr[6] = simBlowerSpeedCmd & 0x0f;

        CANstatus = CAN_NODE_MO_UpdateData(
            &TestNode_LMO_01_Config,
            can_data_arr
        );

        if (CANstatus == CAN_NODE_STATUS_SUCCESS)
        {
            CANstatus = CAN_NODE_MO_Transmit(
                &TestNode_LMO_01_Config
            );
        }

        osDelay(200);
    }
}
