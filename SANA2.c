/******************************************************************************
 * 
 * SANA2 functions
 * 
 ******************************************************************************/

#include <devices/newstyle.h>
#include <devices/sana2.h>
#include <devices/sana2specialstats.h>
#include <devices/sana2wireless.h>
#include <dos/dos.h>
#include <exec/exec.h>
#include <utility/utility.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/utility.h>
#include <clib/alib_protos.h>

#include "GUI.h"
#include "SANA2.h"
#include "Utils.h"

/******************************************************************************
 * 
 * SANA2_GetError()
 * 
 ******************************************************************************/

VOID SANA2_GetError(struct IOSana2Req * iOSana2Req)
{
	switch (iOSana2Req->ios2_Req.io_Error) {
	case IOERR_OPENFAIL:      PutStr("IOERR_OPENFAIL"     ); break;
	case IOERR_ABORTED:       PutStr("IOERR_ABORTED"      ); break;
	case IOERR_NOCMD:         PutStr("IOERR_NOCMD"        ); break;
	case IOERR_BADLENGTH:     PutStr("IOERR_BADLENGTH"    ); break;
	case IOERR_BADADDRESS:    PutStr("IOERR_BADADDRESS"   ); break;
	case IOERR_UNITBUSY:      PutStr("IOERR_UNITBUSY"     ); break;
	case IOERR_SELFTEST:      PutStr("IOERR_SELFTEST"     ); break;
	case S2ERR_NO_ERROR:      PutStr("S2ERR_NO_ERROR"     ); break;
	case S2ERR_NO_RESOURCES:  PutStr("S2ERR_NO_RESOURCES" ); break;
	case S2ERR_BAD_ARGUMENT:  PutStr("S2ERR_BAD_ARGUMENT" ); break;
	case S2ERR_BAD_STATE:     PutStr("S2ERR_BAD_STATE"    ); break;
	case S2ERR_BAD_ADDRESS:   PutStr("S2ERR_BAD_ADDRESS"  ); break;
	case S2ERR_MTU_EXCEEDED:  PutStr("S2ERR_MTU_EXCEEDED" ); break;
	case S2ERR_NOT_SUPPORTED: PutStr("S2ERR_NOT_SUPPORTED"); break;
	case S2ERR_SOFTWARE:      PutStr("S2ERR_SOFTWARE"     ); break;
	case S2ERR_OUTOFSERVICE:  PutStr("S2ERR_OUTOFSERVICE" ); break;
	default:
		Printf("%ld", iOSana2Req->ios2_Req.io_Error);
		break;
	}
	
	if (iOSana2Req->ios2_WireError != S2WERR_GENERIC_ERROR) {
		PutStr("\n");
		switch(iOSana2Req->ios2_WireError) {
		case S2WERR_GENERIC_ERROR:   PutStr("S2WERR_GENERIC_ERROR"  ); break;
		case S2WERR_NOT_CONFIGURED:  PutStr("S2WERR_NOT_CONFIGURED" ); break;
		case S2WERR_UNIT_ONLINE:     PutStr("S2WERR_UNIT_ONLINE"    ); break;
		case S2WERR_UNIT_OFFLINE:    PutStr("S2WERR_UNIT_OFFLINE"   ); break;
		case S2WERR_ALREADY_TRACKED: PutStr("S2WERR_ALREADY_TRACKED"); break;
		case S2WERR_NOT_TRACKED:     PutStr("S2WERR_NOT_TRACKED"    ); break;
		case S2WERR_BUFF_ERROR:      PutStr("S2WERR_BUFF_ERROR"     ); break;
		case S2WERR_SRC_ADDRESS:     PutStr("S2WERR_SRC_ADDRESS"    ); break;
		case S2WERR_DST_ADDRESS:     PutStr("S2WERR_DST_ADDRESS"    ); break;
		case S2WERR_BAD_BROADCAST:   PutStr("S2WERR_BAD_BROADCAST"  ); break;
		case S2WERR_BAD_MULTICAST:   PutStr("S2WERR_BAD_MULTICAST"  ); break;
		case S2WERR_MULTICAST_FULL:  PutStr("S2WERR_MULTICAST_FULL" ); break;
		case S2WERR_BAD_EVENT:       PutStr("S2WERR_BAD_EVENT"      ); break;
		case S2WERR_BAD_STATDATA:    PutStr("S2WERR_BAD_STATDATA"   ); break;
		case S2WERR_IS_CONFIGURED:   PutStr("S2WERR_IS_CONFIGURED"  ); break;
		case S2WERR_NULL_POINTER:    PutStr("S2WERR_NULL_POINTER"   ); break;
		default:
			Printf("%ld", iOSana2Req->ios2_WireError);
			break;
		}
	}
	
	PutStr("\n");
}

/******************************************************************************
 * 
 * SANA2_DeviceQuery()
 * 
 ******************************************************************************/

BOOL SANA2_DeviceQuery(struct IOSana2Req * iOSana2Req, struct Sana2DeviceQuery * query)
{
	if (iOSana2Req != NULL && query != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_DEVICEQUERY;
		iOSana2Req->ios2_StatData = query;

		query->SizeAvailable  = sizeof(struct Sana2DeviceQuery);
		query->SizeSupplied   = 0;
		query->DevQueryFormat = 0;
		query->DeviceLevel    = 0;
		query->AddrFieldSize  = 0;
		query->BPS            = 0;
		query->HardwareType   = 0;
		query->MTU            = 0;
		query->RawMTU         = 0;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetCryptTypes()
 * 
 ******************************************************************************/

BOOL SANA2_GetCryptTypes(struct IOSana2Req * iOSana2Req, APTR poolHeader)
{
	if (iOSana2Req != NULL && poolHeader != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_GETCRYPTTYPES;
		iOSana2Req->ios2_Data = poolHeader;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetDeviceNames()
 * 
 ******************************************************************************/

ULONG SANA2_GetDeviceNames(STRPTR * userArray, ULONG userArraySize)
{
	struct Device * device;
	
	ULONG count = 0;
	
	ITERATE_LIST(&SysBase->DeviceList, struct Device *, device)
	{
		struct MsgPort * msgPort;
		
		if ((msgPort = CreateMsgPort()) != NULL)
		{
			struct IOStdReq * io;
			
			if ((io = (struct IOStdReq *)CreateIORequest(msgPort, 10 * sizeof(struct IOStdReq))) != NULL)
			{
				STRPTR deviceName = device->dd_Library.lib_Node.ln_Name;
				
				if (OpenDevice(deviceName, 0, (struct IORequest *)io, 0) == 0)
				{
					struct NSDeviceQueryResult __aligned nsdqr;
					
					nsdqr.nsdqr_DevQueryFormat    = 0;
					nsdqr.nsdqr_SizeAvailable     = 0;
					nsdqr.nsdqr_DeviceType        = 0;
					nsdqr.nsdqr_DeviceSubType     = 0;
					nsdqr.nsdqr_SupportedCommands = NULL;
					
					io->io_Command = NSCMD_DEVICEQUERY;
					io->io_Data    = &nsdqr;
					io->io_Length  = sizeof(struct NSDeviceQueryResult);
					
					if (DoIO((struct IORequest *)io) == 0)
					{
						if (nsdqr.nsdqr_DeviceType == NSDEVTYPE_SANA2)
						{
							ULONG deviceNameLength = StrLen(deviceName);
							
							if (deviceNameLength > 0)
							{
								if (userArray[count] = AllocVec(StrLen(deviceName), MEMF_PUBLIC|MEMF_CLEAR))
								{
									Strncpy(userArray[count], deviceName, deviceNameLength);
									
									count++;
									
									if (count >= userArraySize)
										break;
								}
							}
						}
					}
					
					CloseDevice((struct IORequest *)io);
				}
				
				DeleteIORequest((struct IORequest *)io);
			}
			
			DeleteMsgPort(msgPort);
		}
	}
	
	return (count);
}

/******************************************************************************
 * 
 * SANA2_OnEvent()
 * 
 ******************************************************************************/

LONG SANA2_Signal(struct MsgPort * msgPort)
{
	if (msgPort != NULL)
	{
		return (msgPort ? (1L << msgPort->mp_SigBit) : (0L));
	}
}

BOOL SANA2_OnEvent(struct IOSana2Req * iOSana2Req, ULONG events)
{
	if (iOSana2Req != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_ONEVENT;
		iOSana2Req->ios2_Req.io_Error   = 0;
		iOSana2Req->ios2_Req.io_Flags   = 0;
		iOSana2Req->ios2_StatData       = 0;
		iOSana2Req->ios2_WireError      = events;
		
		SendIO((struct IORequest *)iOSana2Req);
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetGlobalStats()
 * 
 ******************************************************************************/

BOOL SANA2_GetGlobalStats(struct IOSana2Req * iOSana2Req, struct Sana2DeviceStats * query)
{
	if (iOSana2Req != NULL && query != NULL)
	{
		query->PacketsReceived = 0;
		query->PacketsSent = 0;
		query->BadData = 0;
		query->Overruns = 0;
		query->Unused = 0;
		query->UnknownTypesReceived = 0;
		query->Reconfigurations = 0;
		query->LastStart.tv_secs = 0;
    	
		iOSana2Req->ios2_Req.io_Command = S2_GETGLOBALSTATS;
		iOSana2Req->ios2_StatData = query;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetHardwareType()
 * 
 ******************************************************************************/

BOOL SANA2_GetHardwareType(struct Sana2DeviceQuery * query, STRPTR buffer)
{
	BOOL result = TRUE;
	STRPTR hardwareType = "Unknown";
	
	switch (query->HardwareType) {
		case S2WireType_Ethernet:  hardwareType = "Ethernet";  break;
		case S2WireType_IEEE802:   hardwareType = "IEEE802";   break;
		case S2WireType_Arcnet:    hardwareType = "Arcnet";    break;
		case S2WireType_LocalTalk: hardwareType = "LocalTalk"; break;
		case S2WireType_DyLAN:     hardwareType = "DyLAN";     break;
		case S2WireType_AmokNet:   hardwareType = "AmokNet";   break;
		case S2WireType_Liana:     hardwareType = "Liana";     break;
		case S2WireType_PPP:       hardwareType = "PPP";       break;
		case S2WireType_SLIP:      hardwareType = "SLIP";      break;
		case S2WireType_CSLIP:     hardwareType = "CSLIP";     break;
		case S2WireType_PLIP:      hardwareType = "PLIP";      break;
		default: result = FALSE;
	}
	
	SNPrintf(buffer, 32, "%s %ld Mbits/sec", 
		hardwareType, query->BPS / 1000000);
	
	return (result);
}

/******************************************************************************
 * 
 * SANA2_GetLastStart()
 * 
 ******************************************************************************/

BOOL SANA2_GetLastStart(struct TimeVal * tv, STRPTR buffer)
{
	struct DateTime dt;
	UBYTE strDay[LEN_DATSTRING];
	UBYTE strDate[LEN_DATSTRING];
	UBYTE strTime[LEN_DATSTRING];
	
	if (tv != NULL)
	{
		dt.dat_Format = FORMAT_INT;
		dt.dat_Flags = 0;
		dt.dat_StrDay = strDay;
		dt.dat_StrDate = strDate;
		dt.dat_StrTime = strTime;
		dt.dat_Stamp.ds_Days = (tv->tv_secs / 86400);
		dt.dat_Stamp.ds_Minute = (tv->tv_secs % 86400) / 60;
		dt.dat_Stamp.ds_Tick = (tv->tv_secs % 60) * 50;
		
		if (DateToStr(&dt) == TRUE)
		{
			SNPrintf(buffer, 128, "\033r\033b%s %s %s", strDay, strDate, strTime);
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetNetworkInfo()
 * 
 ******************************************************************************/

BOOL SANA2_GetNetworkInfo(struct IOSana2Req * iOSana2Req, APTR poolHeader)
{
	if (iOSana2Req != NULL && poolHeader != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_GETNETWORKINFO;
		iOSana2Req->ios2_Data = poolHeader;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetNetworks()
 * 
 ******************************************************************************/

BOOL SANA2_GetNetworks(struct IOSana2Req * iOSana2Req, APTR poolHeader)
{
	if (iOSana2Req != NULL && poolHeader != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_GETNETWORKS;
		iOSana2Req->ios2_Data = poolHeader;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetSignalQuality()
 * 
 ******************************************************************************/

BOOL SANA2_GetSignalQuality(struct IOSana2Req * iOSana2Req, struct Sana2SignalQuality * signalQuality)
{
	if (iOSana2Req != NULL && signalQuality != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_GETSIGNALQUALITY;
		iOSana2Req->ios2_StatData = signalQuality;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetSpecialStats()
 * 
 ******************************************************************************/

BOOL SANA2_GetSpecialStats(struct IOSana2Req * iOSana2Req, struct Sana2SpecialStat * query)
{
	if (iOSana2Req != NULL && query != NULL)
	{
		query->RecordCountMax = RECORDCOUNTMAX;
		query->RecordCountSupplied = 0;
    	
		iOSana2Req->ios2_Req.io_Command = S2_GETSPECIALSTATS;
		iOSana2Req->ios2_StatData = query;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_GetStationAddress()
 * 
 ******************************************************************************/

BOOL SANA2_GetStationAddress(struct IOSana2Req * iOSana2Req, STRPTR buffer)
{
	if (iOSana2Req != NULL && buffer != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_GETSTATIONADDRESS;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			UBYTE * address = iOSana2Req->ios2_SrcAddr;
			
			SNPrintf(buffer, 128, "%02lx:%02lx:%02lx:%02lx:%02lx:%02lx", 
				(ULONG)address[0], (ULONG)address[1], 
				(ULONG)address[2], (ULONG)address[3], 
				(ULONG)address[4], (ULONG)address[5]);
			
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_IsSupported()
 * 
 ******************************************************************************/

BOOL SANA2_IsSupported(struct NSDeviceQueryResult * query, UWORD command)
{
	UWORD * commands = (UWORD *)query->nsdqr_SupportedCommands;
	
	while (*commands)
	{
		if (command == *commands)
			return (TRUE);
		
		commands++;
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_ConfigInterface()
 * 
 ******************************************************************************/

BOOL SANA2_ConfigInterface(struct IOSana2Req * iOSana2Req)
{
	if (iOSana2Req != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_CONFIGINTERFACE;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_Offline()
 * 
 ******************************************************************************/

BOOL SANA2_Offline(struct IOSana2Req * iOSana2Req)
{
	if (iOSana2Req != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_OFFLINE;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_Online()
 * 
 ******************************************************************************/

BOOL SANA2_Online(struct IOSana2Req * iOSana2Req)
{
	if (iOSana2Req != NULL)
	{
		iOSana2Req->ios2_Req.io_Command = S2_ONLINE;
		
		if (DoIO((struct IORequest *)iOSana2Req) == S2ERR_NO_ERROR)
		{
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * SANA2_NSDeviceQuery()
 * 
 ******************************************************************************/

BOOL SANA2_NSDeviceQuery(struct IOStdReq * iOStdReq, struct NSDeviceQueryResult * buffer)
{
	if (iOStdReq != NULL && buffer != NULL)
	{
		buffer->nsdqr_DevQueryFormat    = 0;
		buffer->nsdqr_SizeAvailable     = 0;
		buffer->nsdqr_DeviceType        = 0;
		buffer->nsdqr_DeviceSubType     = 0;
		buffer->nsdqr_SupportedCommands = NULL;
		
		iOStdReq->io_Command = NSCMD_DEVICEQUERY;
		iOStdReq->io_Data    = buffer;
		iOStdReq->io_Length  = sizeof(struct NSDeviceQueryResult);
		
		if (DoIO((struct IORequest *)iOStdReq) == 0)
		{
			if (buffer->nsdqr_DeviceType == NSDEVTYPE_SANA2)
			{
				return (TRUE);
			}
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * main()
 * 
 ******************************************************************************/

#if 0

#define MAXDEVICES 16

ULONG main(ULONG argc, STRPTR * argv)
{
	STRPTR deviceNames[MAXDEVICES];
	
	COUNT i, count = SANA2_GetDeviceNames(deviceNames, MAXDEVICES);
	
	Printf("%ld\n", count);
	
	for (i = 0; i < count; i++)
	{
		Printf("%s\n", deviceNames[i]);
		FreeVec(deviceNames[i]);
	}
}

#endif

/******************************************************************************
 * 
 * End of file
 * 
 ******************************************************************************/
