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

// STUDY CASE 1 TIMING
// total execution time = 31.3 micros
// cpu load = 100%

// STUDY CASE 2 TIMING
// total execution time = 31.3 micros
// cpu load at 200000 = 31.3 * 10^-3 / 200


int main(void)
{
  DAVE_STATUS_t status;
  uint32_t elapsed;

  uint32_t timerStatus;
  uint32_t TimerId;

  status = DAVE_Init();           /* Initialization of DAVE APPs  */

  PWM_SetDutyCycle(&PWM_0, 100);
//  TIMER_Start(&TIMER_0);


  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {

    }
  }

  TimerId = SYSTIMER_CreateTimer(SYSTIMER_TICK_PERIOD_US,SYSTIMER_MODE_PERIODIC,(void*)runBlowerTest,NULL);
  if (TimerId != 0U)
  {
	  timerStatus = SYSTIMER_StartTimer(TimerId);
	  if (timerStatus == SYSTIMER_STATUS_SUCCESS)
	  {
		  // Timer is running
	  }
	  else
	  {
		  // Error
	  }
  }

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
	  __WFI();
  }
}
