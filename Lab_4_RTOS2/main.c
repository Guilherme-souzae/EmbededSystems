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

volatile uint32_t g_stat_timer_ticks;

osThreadId tid_BlowerSpeedCtrlThread;
osThreadId tid_BlowerTestThread;

osThreadDef (runBlowerSpeedCtrl, osPriorityHigh, 1, 1024);
osThreadDef (runBlowerTest, osPriorityNormal, 1, 1024);

osMessageQDef(message_q, 5, uint32_t);
osMessageQId message_q_id;

int main(void)
{
  DAVE_STATUS_t status;

  status = DAVE_Init();           /* Initialization of DAVE APPs  */

  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {

    }
  }

  message_q_id = osMessageCreate(osMessageQ(message_q), NULL);

  if (message_q_id == NULL)
  {
      while (1)
      {
      }
  }

  tid_BlowerSpeedCtrlThread =
      osThreadCreate(osThread(runBlowerSpeedCtrl), NULL);

  #ifdef TESTMODE

  tid_BlowerTestThread =
      osThreadCreate(osThread(runBlowerTest), NULL);

  #endif

  osKernelStart();

  while (1) { __WFI(); }
}

void FreeRtosTraceIsr(void)
{
	g_stat_timer_ticks++;
}
