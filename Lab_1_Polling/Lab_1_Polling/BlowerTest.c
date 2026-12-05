/*
 * BlowerTest.c
 *
 *  Created on: 22 Jun 2024
 *      Author: bjackman
 */

#include "DAVE.h"

void runBlowerTest(void)
{
	static uint8_t simBlowerSpeedCmd;
	static uint8_t simRightTempCmd;
	static uint8_t simLeftTempCmd;

	int32_t CANstatus;

	uint32_t elapsed;

	uint8_t can_data_arr[8] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};


	/* set the CAN message data with the simulated signal values. */

	TIMER_Clear( &TIMER_0 );
	TIMER_Start( &TIMER_0 );


	can_data_arr[6] =  simBlowerSpeedCmd & 0x0f;



	CANstatus = CAN_NODE_MO_UpdateData(&TestNode_LMO_01_Config, can_data_arr);

	if (CANstatus == CAN_NODE_STATUS_SUCCESS)
	    {
	      // message object data updated.


	      // transmit message object 0

	      CANstatus = CAN_NODE_MO_Transmit(&TestNode_LMO_01_Config);
	    }


	  TIMER_Stop( &TIMER_0 );
	  elapsed = TIMER_GetTime( &TIMER_0 );

}
