
#include "DAVE.h"

extern osMessageQId message_q_id;

void BcmCanIsr(void)
{
    uint8_t inBlowerSpeedCmd;
    int32_t CANstatus;

    CANstatus = CAN_NODE_MO_GetStatus(
        &BcmNode_LMO_01_Config
    );

    if (CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)
    {
        CAN_NODE_MO_ClearStatus(
            &BcmNode_LMO_01_Config,
            XMC_CAN_MO_RESET_STATUS_RX_PENDING
        );

        CAN_NODE_MO_Receive(&BcmNode_LMO_01_Config);

        inBlowerSpeedCmd =
            BcmNode_LMO_01_Config.mo_ptr->can_data_byte[6];

        osMessagePut(message_q_id, inBlowerSpeedCmd, 0);
    }
}
