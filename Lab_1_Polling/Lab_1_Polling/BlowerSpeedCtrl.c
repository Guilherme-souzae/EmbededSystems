/*
 * BlowerSpeed.c
 *
 *  Created on: 18 Jun 2024
 *      Author: bjackman
 */
#include "DAVE.h"

void runBlowerSpeedCtrl(void)
{
	static uint8_t inBlowerSpeedCmd;
	static uint8_t inRightTempCmd;
	static uint8_t inLeftTempCmd;

	uint32_t elapsed;

	int32_t CANstatus;

//	TIMER_Clear( &TIMER_0 );
//	TIMER_Start( &TIMER_0 );


	/* Check if a new CAN message was received in message object 0  */

	CANstatus = CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config);

	// Check receive pending status

	if ( CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)

	{
	    // Clear flag status if message received
	    CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

	    // Read the received Message object and store the received data in the MO structure.
	    CAN_NODE_MO_Receive(&BcmNode_LMO_01_Config);

	    // Extract blower speed signal from the received message


	   inBlowerSpeedCmd = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[6];

	   // set the board LEDs to reflect the current blower speed.  Note that the outputs are ACTIVE LOW!

	   if ( inBlowerSpeedCmd & 0x01 )
		   DIGITAL_IO_SetOutputLow(&LED0);
	   else
		   DIGITAL_IO_SetOutputHigh(&LED0);

	   if ( inBlowerSpeedCmd & 0x02 )
	   		   DIGITAL_IO_SetOutputLow(&LED1);
	   else
	   		   DIGITAL_IO_SetOutputHigh(&LED1);

	   if ( inBlowerSpeedCmd & 0x04 )
	   		   DIGITAL_IO_SetOutputLow(&LED2);
	   else
	   		   DIGITAL_IO_SetOutputHigh(&LED2);

	}

//	   TIMER_Stop( &TIMER_0 );
//	   elapsed = TIMER_GetTime( &TIMER_0 );



}



