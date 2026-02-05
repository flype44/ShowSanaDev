/******************************************************************************
*  
* Timer.h
* 
*******************************************************************************/

#include <dos/dos.h>
#include <exec/exec.h>
#include <utility/utility.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/utility.h>
#include <clib/alib_protos.h>

#include "Timer.h"

/******************************************************************************
*  
* Globals
*  
*******************************************************************************/

struct MsgPort * h_TimerPort;
struct TimeRequest * h_TimerRequest;

/******************************************************************************
*  
* TimerOpen()
*  
*******************************************************************************/

BOOL TimerOpen(VOID)
{
	BOOL result = FALSE;
	
	if (h_TimerPort = CreateMsgPort())
	{
		if (h_TimerRequest = (struct TimeRequest *)CreateIORequest(h_TimerPort, sizeof(struct TimeRequest)))
		{
			if (OpenDevice(TIMERNAME, UNIT_VBLANK, (struct IORequest *)h_TimerRequest, 0L) == 0)
			{
				result = TRUE;
			}
		}
	}
	
	return result;
}

/******************************************************************************
*  
* TimerClose()
*  
*******************************************************************************/

VOID TimerClose(VOID)
{
	if (h_TimerRequest != NULL)
	{
		if (!CheckIO((struct IORequest *)h_TimerRequest))
		{
			AbortIO((struct IORequest *)h_TimerRequest);
			Delay(1);
		}
		
		CloseDevice((struct IORequest *)h_TimerRequest);
		DeleteIORequest((struct IORequest *)h_TimerRequest);
		h_TimerRequest = NULL;
	}
	
	if (h_TimerPort != NULL)
	{
		DeleteMsgPort(h_TimerPort);
		h_TimerPort = NULL;
	}
}

/******************************************************************************
*  
* TimerSignal()
*  
*******************************************************************************/

LONG TimerSignal(VOID)
{
	return (h_TimerPort ? (1L << h_TimerPort->mp_SigBit) : (0L));
}

/******************************************************************************
*  
* TimerSend()
*  
*******************************************************************************/

VOID TimerSend(VOID)
{
	(h_TimerRequest)->tr_time.tv_secs    = (1);
	(h_TimerRequest)->tr_time.tv_micro   = (0);
	(h_TimerRequest)->tr_node.io_Command = TR_ADDREQUEST;
	
	SendIO((struct IORequest *)h_TimerRequest);
}

/******************************************************************************
*  
* End of file
*  
*******************************************************************************/
