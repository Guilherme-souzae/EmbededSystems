/*
 * main.c
 *
 *  Created on: 2024 Jun 18 16:50:32
 *  Author: bjackman
 */




#include <BlowerSpeedCtrl.h>
#include <BlowerTest.h>
#include <EventLogger.h>

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)


/**

 * @brief main() - Application entry point
 *
 * <b>Details of function</b><br>
 * This routine is the application entry point. It is invoked by the device startup code. It is responsible for
 * invoking the APP initialization dispatcher routine - DAVE_Init() and hosting the place-holder for user application
 * code.
 */


int main(void)
{
  DAVE_STATUS_t status;
  uint32_t elapsed;

  status = DAVE_Init();           /* Initialization of DAVE APPs  */

//  TIMER_Start(&TIMER_0);


  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {

    }
  }

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
//	  TIMER_Start( &TIMER_0 );
//	  TIMER_Clear( &TIMER_0 );
	  runBlowerSpeedCtrl();

#ifdef TESTMODE

	  runBlowerTest();

#endif
//	  TIMER_Stop( &TIMER_0 );
//	  elapsed = TIMER_GetTime( &TIMER_0 );
  }
}
