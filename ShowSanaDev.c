#define MUI_OBSOLETE

#include <devices/newstyle.h>
#include <devices/sana2.h>
#include <devices/sana2specialstats.h>
#include <devices/sana2wireless.h>
#include <dos/dos.h>
#include <dos/rdargs.h>
#include <exec/exec.h>
#include <exec/types.h>
#include <exec/errors.h>
#include <exec/memory.h>
#include <exec/devices.h>
#include <intuition/intuition.h>
#include <libraries/gadtools.h>
#include <libraries/mui.h>
#include <mui/Lamp_mcc.h>
#include <mui/NListview_mcc.h>
#include <mui/NFloattext_mcc.h>
#include <utility/utility.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/muimaster.h>
#include <proto/utility.h>
#include <clib/alib_protos.h>

#include "GUI.h"
#include "SANA2.h"
#include "Timer.h"
#include "ShowSanaDev.h"

/******************************************************************************
 * 
 * Externs
 * 
 ******************************************************************************/

extern struct ExecBase * SysBase;
extern struct DosLibrary * DOSBase;
extern struct Library * UtilityBase;
extern struct Library * MUIMasterBase;

/******************************************************************************
 * 
 * Globals
 * 
 ******************************************************************************/

struct ObjApp * appMain;

ULONG deviceIndex = 0;

ULONG networkArrayLength = 0;
BOOL networkArrayPopulated = FALSE;

UBYTE NetworkArray[16][256];

#define MAXDEVICES 16

ULONG timer5Sec = 0;
ULONG timer30Sec = 0;
ULONG oldTotalPackets = 0;

APTR poolHeader = NULL;

BOOL isOnline = FALSE;
BOOL isConnected = FALSE;
BOOL pendingSana2Req = FALSE;

struct IOStdReq * iOStdReq = NULL;
struct IOSana2Req * iOSana2Req = NULL;
struct MsgPort * sana2msgPort = NULL;

struct Sana2DeviceStats    __aligned sana2DeviceStats;
struct Sana2DeviceQuery    __aligned sana2DeviceQuery;
struct Sana2SpecialStat    __aligned sana2SpecialStat;
struct Sana2SignalQuality  __aligned sana2SignalQuality;
struct NSDeviceQueryResult __aligned nSDeviceQueryResult;

STRPTR deviceNames[MAXDEVICES];

/******************************************************************************
 * 
 * Prototypes
 * 
 ******************************************************************************/

BOOL OpenLibs(VOID);
VOID CloseLibs(VOID);

BOOL MyOpenDevice(STRPTR deviceName);
VOID MyCloseDevice(VOID);

VOID GetIdString(struct Device *, STRPTR);
BOOL GetCryptTypes(struct IOSana2Req *);
BOOL GetGlobalStats(struct IOSana2Req *);
BOOL GetNetworkInfo(struct IOSana2Req *);
BOOL GetNetworks(struct IOSana2Req *);
BOOL GetSignalQuality(struct IOSana2Req *);
BOOL GetSpecialStats(struct IOSana2Req *);

VOID ProcessEvent_About(VOID);
VOID ProcessEvent_AboutMUI(VOID);
VOID ProcessEvent_MUISettings(VOID);
VOID ProcessEvent_Hide(VOID);
VOID ProcessEvent_Select(VOID);
VOID ProcessEvent_Update(VOID);
VOID ProcessEvent_Timer_1Sec(VOID);
VOID ProcessEvent_Timer_5Sec(VOID);
VOID ProcessEvent_Timer_30Sec(VOID);
VOID ProcessEvents(VOID);

/******************************************************************************
 * 
 * GetIdString()
 * 
 ******************************************************************************/

VOID GetIdString(struct Device * device, STRPTR buffer)
{
	STRPTR dst = buffer;
	STRPTR src = device->dd_Library.lib_IdString;
	if (src[0] == '$' && src[1] == 'V') src += 6;
	while (*src && *src != 0x0A) *dst++ = *src++;
	*dst = 0;
}

/******************************************************************************
 * 
 * GetCryptTypes()
 * 
 ******************************************************************************/

BOOL GetCryptTypes(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETCRYPTTYPES))
		return (FALSE);
	
	if (SANA2_GetCryptTypes(iOSana2Req, poolHeader) == TRUE)
	{
		ULONG i;
		STRPTR s = appMain->STR_TX_CryptTypes;
		UBYTE * types = (UBYTE *)iOSana2Req->ios2_StatData;
		
		Strncpy(s, MUIX_R, 2+1); s+=2;
		
		for (i = 0; i < iOSana2Req->ios2_DataLength; i++)
		{
			switch (types[i])
			{
			case S2ENC_NONE: Strncpy(s, " NONE", 5+1); s+=5; break;
			case S2ENC_CCMP: Strncpy(s, " CCMP", 5+1); s+=5; break;
			case S2ENC_TKIP: Strncpy(s, " TKIP", 5+1); s+=5; break;
			case S2ENC_WEP:  Strncpy(s, " WEP",  4+1); s+=4; break;
			default:         Strncpy(s, " ?",    2+1); s+=2; break;
			}
		}
		
		s[0] = 0;
		
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * GetGlobalStats()
 * 
 ******************************************************************************/

BOOL GetGlobalStats(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETGLOBALSTATS))
		return (FALSE);
	
	if (SANA2_GetGlobalStats(iOSana2Req, &sana2DeviceStats) == TRUE)
	{
		ULONG totalPackets = sana2DeviceStats.PacketsReceived + 
			sana2DeviceStats.PacketsSent;
		
		appMain->TrafficMax -= 10;
		
		appMain->Traffic = totalPackets - oldTotalPackets;
		
		if (appMain->TrafficMax < 10)
			appMain->TrafficMax = 10;
		
		if (appMain->Traffic < 1000) {
			if (appMain->TrafficMax < appMain->Traffic)
				appMain->TrafficMax = appMain->Traffic;
		}
		
		oldTotalPackets = totalPackets;
		
		SNPrintf(appMain->STR_TX_PacketsReceived, 127, 
			MUIX_R "%ld packet%s", sana2DeviceStats.PacketsReceived,
				(sana2DeviceStats.PacketsReceived < 2) ? "" : "s");
		
		SNPrintf(appMain->STR_TX_PacketsSent, 127, 
			MUIX_R "%ld packet%s", sana2DeviceStats.PacketsSent,
				(sana2DeviceStats.PacketsSent < 2) ? "" : "s");
		
		SNPrintf(appMain->STR_TX_BadData, 127, 
			MUIX_R "%ld packet%s", sana2DeviceStats.BadData,
				(sana2DeviceStats.BadData < 2) ? "" : "s");
		
		SNPrintf(appMain->STR_TX_UnknownTypes, 127, 
			MUIX_R "%ld orphan%s", sana2DeviceStats.UnknownTypesReceived,
				(sana2DeviceStats.UnknownTypesReceived < 2) ? "" : "s");
		
		SNPrintf(appMain->STR_TX_Overruns, 127, 
			MUIX_R "%ld hardware miss%s", sana2DeviceStats.Overruns,
				(sana2DeviceStats.Overruns < 2) ? "" : "es");
		
		SNPrintf(appMain->STR_TX_Reconfigurations, 127, 
			MUIX_R "%ld network reconfiguration%s", sana2DeviceStats.Reconfigurations,
				(sana2DeviceStats.Reconfigurations < 2) ? "" : "s");
		
		SANA2_GetLastStart(&sana2DeviceStats.LastStart, 
			appMain->STR_TX_LastStart);
		
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * GetSpecialStats()
 * 
 ******************************************************************************/

BOOL GetSpecialStats(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETSPECIALSTATS))
		return (FALSE);
	
	if (SANA2_GetSpecialStats(iOSana2Req, &sana2SpecialStat) == TRUE)
	{
		ULONG i;
		
		for (i = 0; i < sana2SpecialStat.RecordCountSupplied; i++)
		{
			struct Sana2SpecialStatRecord * record = &sana2SpecialStat.Record[i];
			
			switch (record->Type)
			{
			case S2SS_ETHERNET_BADMULTICAST:
				SNPrintf(appMain->STR_TX_BadMulticast, 127, 
					MUIX_R "%ld packet%s", record->Count,
					(record->Count < 2) ? "" : "s");
				break;
			case S2SS_ETHERNET_FIFO_UNDERRUNS:
				SNPrintf(appMain->STR_TX_Underruns, 127, 
					MUIX_R "%ld host miss%s", record->Count,
					(record->Count < 2) ? "" : "es");
				break;
			case S2SS_ETHERNET_RETRIES:
				SNPrintf(appMain->STR_TX_Retries, 127, 
					MUIX_R "%ld retries", record->Count,
					(record->Count < 2) ? "y" : "ies");
				break;
			}
		}
		
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * GetNetworks()
 * 
 ******************************************************************************/

BOOL GetNetworks(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETNETWORKS))
		return (FALSE);
	
	if (SANA2_GetNetworks(iOSana2Req, poolHeader) == TRUE)
	{
		ULONG i;
		
		APTR * buffer = (APTR *)iOSana2Req->ios2_StatData;
		
		networkArrayLength = 0;
		
		for (i = 0; i < iOSana2Req->ios2_DataLength; i++)
		{
			struct TagItem * tags = (struct TagItem *)buffer[i];
			UBYTE * bssid = (UBYTE *)GetTagData(S2INFO_BSSID, 0, tags);
			
			Printf("%s" NSEP "%02lx:%02lx:%02lx:%02lx:%02lx:%02lx" NSEP \
				MUIX_R "%s GHz" NSEP MUIX_R "%ld" NSEP MUIX_R "%ld dB\n", 
				GetTagData(S2INFO_SSID, 0, tags),
				(ULONG)bssid[0], (ULONG)bssid[1],
				(ULONG)bssid[2], (ULONG)bssid[3],
				(ULONG)bssid[4], (ULONG)bssid[5],
				GetTagData(S2INFO_Band, 0, tags) ? "2.4" : "5",
				GetTagData(S2INFO_Channel, 0, tags),
				GetTagData(S2INFO_Signal, -90, tags) - 
				GetTagData(S2INFO_Noise, -90, tags)
			);
			
			SNPrintf(NetworkArray[i], 200, 
				"%s" NSEP "%02lx:%02lx:%02lx:%02lx:%02lx:%02lx" NSEP \
				MUIX_R "%s GHz" NSEP MUIX_R "%ld" NSEP MUIX_R "%ld dB", 
				GetTagData(S2INFO_SSID, 0, tags),
				(ULONG)bssid[0], (ULONG)bssid[1],
				(ULONG)bssid[2], (ULONG)bssid[3],
				(ULONG)bssid[4], (ULONG)bssid[5],
				GetTagData(S2INFO_Band, 0, tags) ? "2.4" : "5",
				GetTagData(S2INFO_Channel, 0, tags),
				GetTagData(S2INFO_Signal, -90, tags) - 
				GetTagData(S2INFO_Noise, -90, tags)
			);
			
			networkArrayLength++;
		}
		
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * GetNetworkInfo()
 * 
 ******************************************************************************/

BOOL GetNetworkInfo(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETNETWORKINFO))
		return (FALSE);
	
	if (SANA2_GetNetworkInfo(iOSana2Req, poolHeader) == TRUE)
	{
		struct TagItem * tags;
		
		if (tags = (struct TagItem *)iOSana2Req->ios2_StatData)
		{
			UBYTE * address = (UBYTE *)GetTagData(S2INFO_BSSID, 0, tags);
			
			SNPrintf(appMain->STR_TX_BSSID, 32, 
				MUIX_R "%02lx:%02lx:%02lx:%02lx:%02lx:%02lx", 
				(ULONG)address[0], (ULONG)address[1], 
				(ULONG)address[2], (ULONG)address[3], 
				(ULONG)address[4], (ULONG)address[5]);
			
			SNPrintf(appMain->STR_TX_SSID, 32, MUIX_B MUIX_R "%s", 
				GetTagData(S2INFO_SSID, 0, tags));
			
			SNPrintf(appMain->STR_TX_Channel, 32, MUIX_R "%ld", 
				GetTagData(S2INFO_Channel, 0, tags));
			
			SNPrintf(appMain->STR_TX_Bandwidth, 32, MUIX_R "%s", 
				GetTagData(S2INFO_Band, 0, tags) == 0 ? 
					(MUIX_R "5 GHz") : (MUIX_R "2.4 GHz"));
			
			return (TRUE);
		}
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * GetSignalQuality()
 * 
 ******************************************************************************/

BOOL GetSignalQuality(struct IOSana2Req * iOSana2Req)
{
	if (!SANA2_IsSupported(&nSDeviceQueryResult, S2_GETSIGNALQUALITY))
		return (FALSE);
	
	if (SANA2_GetSignalQuality(iOSana2Req, &sana2SignalQuality) == TRUE)
	{
		appMain->NoiseLevel = sana2SignalQuality.NoiseLevel;
		appMain->SignalLevel = sana2SignalQuality.SignalLevel;
		appMain->SignalQuality = sana2SignalQuality.SignalLevel - 
			sana2SignalQuality.NoiseLevel;
		
		return (TRUE);
	}
	
	return (FALSE);
}

/******************************************************************************
 * 
 * MyOpenDevice()
 * 
 ******************************************************************************/

BOOL MyOpenDevice(STRPTR deviceName)
{
	BOOL result = FALSE;
	
	MyCloseDevice();
	
	PutStr("DEBUG1\n");
	if ((sana2msgPort = CreateMsgPort()) != NULL)
	{
		PutStr("DEBUG2\n");
		if ((iOStdReq = (struct IOStdReq *)CreateIORequest(sana2msgPort, 10 * sizeof(struct IOStdReq))) != NULL)
		{
			PutStr("DEBUG3\n");
			if (OpenDevice(deviceName, 0, (struct IORequest *)iOStdReq, 0) == 0)
			{
				PutStr("DEBUG4\n");
				if (SANA2_NSDeviceQuery(iOStdReq, &nSDeviceQueryResult) == TRUE)
				{
					struct Unit * unit = iOStdReq->io_Unit;
					struct Device * device = iOStdReq->io_Device;
					
					poolHeader = CreatePool(MEMF_PUBLIC|MEMF_CLEAR, POOLPUDDLESIZE, POOLTHRESHSIZE);
					
					Printf("flags: %02lx\n", (ULONG)unit->unit_flags);
					Printf("opencnt: %ld\n", (ULONG)unit->unit_OpenCnt);
					
					PutStr("DEBUG5\n");
					
					GetIdString(device, appMain->STR_TX_Version);
					
					SNPrintf(appMain->STR_TX_Device, 127, MUIX_B "%s %ld.%ld", 
						device->dd_Library.lib_Node.ln_Name,
						(ULONG)device->dd_Library.lib_Version,
						(ULONG)device->dd_Library.lib_Revision);
					
					SNPrintf(appMain->STR_TX_OpenCnt, 127, "%ld opened", 
						(ULONG)device->dd_Library.lib_OpenCnt);
					
					// TODO: implement.
					SNPrintf(appMain->STR_TX_SupportedCommands, 2048, 
						"CMD_READ\nCMD_WRITE\nCMD_FLUSH\nNSCMD_DEVICEQUERY\nS2_DEVICEQUERY\nS2_GETSTATIONADDRESS\nS2_CONFIGINTERFACE\nS2_ADDMULTICASTADDRESS\n");
					
					if (SANA2_DeviceQuery((struct IOSana2Req *)iOStdReq, &sana2DeviceQuery) == TRUE)
					{
						SNPrintf(appMain->STR_TX_AddrFieldSize, 127, "%ld bits (%ld bytes)", 
							(ULONG)sana2DeviceQuery.AddrFieldSize,
							(ULONG)(sana2DeviceQuery.AddrFieldSize+7)/8);
						
						SNPrintf(appMain->STR_TX_MTU, 127, "%ld bytes", 
							(ULONG)sana2DeviceQuery.MTU);
						
						if (sana2DeviceQuery.SizeSupplied > 30)
						{
							SNPrintf(appMain->STR_TX_RawMTU, 127, "%ld bytes", 
								(ULONG)sana2DeviceQuery.RawMTU);
						}
						else
						{
							Strncpy(appMain->STR_TX_RawMTU, MUIX_PH "n/a", 6);
						}
						
						if (SANA2_GetHardwareType(&sana2DeviceQuery, 
							appMain->STR_TX_HardwareType) == FALSE)
						{
							Strncpy(appMain->STR_TX_HardwareType, MUIX_PH "n/a", 6);
						}
						
						if (SANA2_GetStationAddress((struct IOSana2Req *)iOStdReq, 
							appMain->STR_TX_StationAddress) == FALSE)
						{
							Strncpy(appMain->STR_TX_StationAddress, MUIX_PH "n/a", 6);
						}
					}
					
					result = TRUE;
				}
			}
		}
	}
	
	return (result);
}

/******************************************************************************
 * 
 * MyCloseDevice()
 * 
 ******************************************************************************/

VOID MyCloseDevice(VOID)
{
	if (pendingSana2Req == TRUE)
	{
		// TODO: WaitIO() AbortIO()
		pendingSana2Req = FALSE;
	}
	
	if (iOStdReq != NULL)
	{
		if (iOStdReq->io_Device)
		{
			CloseDevice((struct IORequest *)iOStdReq);
		}
		
		DeleteIORequest((struct IORequest *)iOStdReq);
		iOStdReq = NULL;
	}
	
	if (sana2msgPort != NULL)
	{
		DeleteMsgPort(sana2msgPort);
		sana2msgPort = NULL;
	}
	
	if (poolHeader != NULL)
	{
		DeletePool(poolHeader);
		poolHeader = NULL;
	}
}

/******************************************************************************
 * 
 * ProcessEvent_About()
 * 
 ******************************************************************************/

VOID ProcessEvent_About(VOID)
{
	MUI_RequestA(appMain->App, 
		appMain->WI_Main, 0, 
		"About", "_Continue", 
		APP_ABOUT, TAG_END);
}

/******************************************************************************
 * 
 * ProcessEvent_AboutMUI()
 * 
 ******************************************************************************/

VOID ProcessEvent_AboutMUI(VOID)
{
	Object *win = AboutmuiObject,
		MUIA_Window_RefWindow, appMain->WI_Main,
		MUIA_Aboutmui_Application, appMain->App,
		End;
	
	set(win, MUIA_Window_Open, TRUE);
}

/******************************************************************************
 * 
 * ProcessEvent_MUISettings()
 * 
 ******************************************************************************/

VOID ProcessEvent_MUISettings(VOID)
{
	DoMethod(appMain->App, 
		MUIM_Application_OpenConfigWindow, 0, 
		MAKE_ID('A','S','A','N'));
}

/******************************************************************************
 * 
 * ProcessEvent_Hide()
 * 
 ******************************************************************************/

VOID ProcessEvent_Hide(VOID)
{
	set(appMain->App, 
		MUIA_Application_Iconified, TRUE);
}

/******************************************************************************
 * 
 * ProcessEvent_Select()
 * 
 ******************************************************************************/

VOID ProcessEvent_Select(VOID)
{
	ULONG active;
	
	get(appMain->CY_Devices, MUIA_Cycle_Active, &active);
	
	if (MyOpenDevice(deviceNames[active]))
	{
		// Main tab
		
		set(appMain->TX_Device, MUIA_Text_Contents, 
			appMain->STR_TX_Device);
		
		set(appMain->TX_OpenCnt, MUIA_Text_Contents, 
			appMain->STR_TX_OpenCnt);
		
		set(appMain->TX_Version, MUIA_Text_Contents, 
			appMain->STR_TX_Version);
		
		set(appMain->TX_HardwareType, MUIA_Text_Contents, 
			appMain->STR_TX_HardwareType);
		
		set(appMain->TX_MTU, MUIA_Text_Contents, 
			appMain->STR_TX_MTU);
		
		set(appMain->TX_RawMTU, MUIA_Text_Contents, 
			appMain->STR_TX_RawMTU);
		
		set(appMain->TX_AddrFieldSize, MUIA_Text_Contents, 
			appMain->STR_TX_AddrFieldSize);
		
		set(appMain->TX_StationAddress, MUIA_Text_Contents, 
			appMain->STR_TX_StationAddress);
		
		set(appMain->LV_SupportedCommands, MUIA_Floattext_Text, 
			appMain->STR_TX_SupportedCommands);
		
		// Other tabs
		
		ProcessEvent_Timer_1Sec();
		ProcessEvent_Timer_5Sec();
		ProcessEvent_Timer_30Sec();
	}
}

/******************************************************************************
 * 
 * ProcessEvent_Config()
 * 
 ******************************************************************************/

VOID ProcessEvent_Config(VOID)
{
	if (SANA2_ConfigInterface((struct IOSana2Req *)iOStdReq) == TRUE)
	{
		Printf("SANA2_ConfigInterface() succeeded!\n");
	}
	else
	{
		Printf("SANA2_ConfigInterface() failed!\n");
	}
	
	SANA2_GetError((struct IOSana2Req *)iOStdReq);
}

/******************************************************************************
 * 
 * ProcessEvent_Online()
 * 
 ******************************************************************************/

VOID ProcessEvent_Online(VOID)
{
	if (SANA2_Online((struct IOSana2Req *)iOStdReq) == TRUE)
	{
		Printf("SANA2_Online() succeeded!\n");
	}
	else
	{
		Printf("SANA2_Online() failed!\n");
	}
	
	SANA2_GetError((struct IOSana2Req *)iOStdReq);
}

/******************************************************************************
 * 
 * ProcessEvent_Offline()
 * 
 ******************************************************************************/

VOID ProcessEvent_Offline(VOID)
{
	if (SANA2_Online((struct IOSana2Req *)iOStdReq) == TRUE)
	{
		Printf("SANA2_Offline() succeeded!\n");
	}
	else
	{
		Printf("SANA2_Offline() failed!\n");
	}
	
	SANA2_GetError((struct IOSana2Req *)iOStdReq);
}

/******************************************************************************
 * 
 * ProcessEvent_Update()
 * 
 ******************************************************************************/

VOID ProcessEvent_Update(VOID)
{
	ULONG count = SANA2_GetDeviceNames(deviceNames, MAXDEVICES);
	
	if (count == 0)
	{
		deviceNames[0] = "No device";
		deviceNames[0] = NULL;
	}
	
	SNPrintf(appMain->STR_TX_Title, 127, 
		"Network devices (%ld)", count);
	
	set(appMain->GR_Devices, MUIA_FrameTitle, 
		appMain->STR_TX_Title);
	
	set(appMain->CY_Devices, MUIA_Cycle_Entries, 
		deviceNames);
	
	set(appMain->GR_Devices, MUIA_ShowMe, FALSE);
	set(appMain->GR_Devices, MUIA_ShowMe, TRUE);
}

/******************************************************************************
 * 
 * ProcessEvent_Timer1Sec()
 * 
 ******************************************************************************/

ULONG onlineColor = MUIV_Lamp_Color_Off;
ULONG connectedColor = MUIV_Lamp_Color_Off;

VOID ProcessEvent_Timer_1Sec(VOID)
{
	// StatusBar
	
	if (isOnline == TRUE) {
		onlineColor = (onlineColor == MUIV_Lamp_Color_Ok) ? 
			MUIV_Lamp_Color_Processing : MUIV_Lamp_Color_Ok;
	}
	else {
		onlineColor = (onlineColor == MUIV_Lamp_Color_Off) ? 
			MUIV_Lamp_Color_LookingUp : MUIV_Lamp_Color_Off;
	}
	
	if (isOnline == TRUE) {
		connectedColor = (connectedColor == MUIV_Lamp_Color_Ok) ? 
			MUIV_Lamp_Color_Processing : MUIV_Lamp_Color_Ok;
	}
	else {
		connectedColor = (connectedColor == MUIV_Lamp_Color_Off) ? 
			MUIV_Lamp_Color_LookingUp : MUIV_Lamp_Color_Off;
	}
	
	set(appMain->LP_StatusBarItem1, MUIA_Lamp_Color, onlineColor);
	set(appMain->LP_StatusBarItem2, MUIA_Lamp_Color, connectedColor);
	
	// GlobalStats
	
	if (GetGlobalStats((struct IOSana2Req *)iOStdReq))
	{
		set(appMain->TX_LastStart, MUIA_Text_Contents, 
			appMain->STR_TX_LastStart);
		
		set(appMain->TX_PacketsReceived, MUIA_Text_Contents, 
			appMain->STR_TX_PacketsReceived);
		
		set(appMain->TX_PacketsSent, MUIA_Text_Contents, 
			appMain->STR_TX_PacketsSent);
		
		set(appMain->TX_BadData, MUIA_Text_Contents, 
			appMain->STR_TX_BadData);
		
		set(appMain->TX_Overruns, MUIA_Text_Contents, 
			appMain->STR_TX_Overruns);
		
		set(appMain->TX_UnknownTypes, MUIA_Text_Contents, 
			appMain->STR_TX_UnknownTypes);
		
		set(appMain->TX_Reconfigurations, MUIA_Text_Contents, 
			appMain->STR_TX_Reconfigurations);
		
		set(appMain->GA_Traffic, MUIA_Gauge_Current, 
			appMain->Traffic);
		
		set(appMain->GA_Traffic, MUIA_Gauge_Max, 
			appMain->TrafficMax);
		
		set(appMain->GA_Traffic, MUIA_Gauge_InfoText, 
			(appMain->Traffic < 2) ? (MUIX_R "%ld packet") : (MUIX_R "%ld packets"));
	}
	else
	{
		set(appMain->GA_Traffic, MUIA_Gauge_Current, 0);
		set(appMain->GA_Traffic, MUIA_Gauge_Max, 10);
		set(appMain->GA_Traffic, MUIA_Gauge_InfoText, MUIX_R "%ld packet");
		set(appMain->TX_PacketsReceived, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_PacketsSent, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_BadData, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Overruns, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_UnknownTypes, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Reconfigurations, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
	}
	
	// SpecialStats
	
	if (GetSpecialStats((struct IOSana2Req *)iOStdReq))
	{
		set(appMain->TX_BadMulticast, MUIA_Text_Contents, 
			appMain->STR_TX_BadMulticast);
		
		set(appMain->TX_Underruns, MUIA_Text_Contents, 
			appMain->STR_TX_Underruns);
		
		set(appMain->TX_Retries, MUIA_Text_Contents, 
			appMain->STR_TX_Retries);
	}
	else
	{
		set(appMain->TX_BadMulticast, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Underruns, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Retries, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
	}
	
	// SignalQuality
	
	if (GetSignalQuality((struct IOSana2Req *)iOStdReq))
	{
		set(appMain->GA_NoiseLevel, MUIA_Gauge_Current, appMain->NoiseLevel * -1);
		set(appMain->GA_NoiseLevel, MUIA_Gauge_Max, 100);
		set(appMain->GA_NoiseLevel, MUIA_Gauge_InfoText, MUIX_R "-%ld dBm");

		set(appMain->GA_SignalLevel, MUIA_Gauge_Current, appMain->SignalLevel * -1);
		set(appMain->GA_SignalLevel, MUIA_Gauge_Max, 100);
		set(appMain->GA_SignalLevel, MUIA_Gauge_InfoText, MUIX_R "-%ld dBm");

		set(appMain->GA_SignalQuality, MUIA_Gauge_Current, appMain->SignalQuality);
		set(appMain->GA_SignalQuality, MUIA_Gauge_Max, 50);
		set(appMain->GA_SignalQuality, MUIA_Gauge_InfoText, MUIX_R "%ld dB ");
	}
	else
	{
		set(appMain->GA_NoiseLevel, MUIA_Gauge_Current, 0);
		set(appMain->GA_NoiseLevel, MUIA_Gauge_Max, 100);
		set(appMain->GA_NoiseLevel, MUIA_Gauge_InfoText, MUIX_R "%ld dBm");
		
		set(appMain->GA_SignalLevel, MUIA_Gauge_Current, 0);
		set(appMain->GA_SignalLevel, MUIA_Gauge_Max, 100);
		set(appMain->GA_SignalLevel, MUIA_Gauge_InfoText, MUIX_R "%ld dBm");
		
		set(appMain->GA_SignalQuality, MUIA_Gauge_Current, 0);
		set(appMain->GA_SignalQuality, MUIA_Gauge_Max, 50);
		set(appMain->GA_SignalQuality, MUIA_Gauge_InfoText, MUIX_R "%ld dB ");
	}
}

/******************************************************************************
 * 
 * ProcessEvent_Timer5Sec()
 * 
 ******************************************************************************/

VOID ProcessEvent_Timer_5Sec(VOID)
{
	// NetworkInfo
	
	if (GetNetworkInfo((struct IOSana2Req *)iOStdReq))
	{
		set(appMain->TX_SSID, MUIA_Text_Contents, 
			appMain->STR_TX_SSID);
		
		set(appMain->TX_BSSID, MUIA_Text_Contents, 
			appMain->STR_TX_BSSID);
		
		set(appMain->TX_Bandwidth, MUIA_Text_Contents, 
			appMain->STR_TX_Bandwidth);
		
		set(appMain->TX_Channel, MUIA_Text_Contents, 
			appMain->STR_TX_Channel);
	}
	else
	{
		set(appMain->TX_SSID, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_BSSID, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Bandwidth, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
		set(appMain->TX_Channel, MUIA_Text_Contents, MUIX_R MUIX_PH "n/a");
	}
	
	// CryptTypes
	
	if (GetCryptTypes((struct IOSana2Req *)iOStdReq))
	{
		set(appMain->TX_CryptTypes, MUIA_Text_Contents, 
			appMain->STR_TX_CryptTypes);
	}
	else
	{
		set(appMain->TX_CryptTypes, MUIA_Text_Contents, 
			MUIX_R MUIX_PH "n/a");
	}
}

/******************************************************************************
 * 
 * ProcessEvent_Timer30Sec()
 * 
 ******************************************************************************/

VOID ProcessEvent_Timer_30Sec(VOID)
{
	Printf("GetNetworks() ...\n");
	
	if (GetNetworks((struct IOSana2Req *)iOStdReq))
	{
		COUNT i;
		Printf("GetNetworks() done.\n");
		
		DoMethod(appMain->LI_Text, MUIM_List_Clear);
		set(appMain->LI_Text, MUIA_List_Quiet, TRUE);
		
		for (i = 0; i < networkArrayLength; i++)
		{
			DoMethod(appMain->LI_Text, MUIM_List_InsertSingle, 
				NetworkArray[i], MUIV_List_Insert_Top);	
		}
		
		set(appMain->LI_Text, MUIA_List_Quiet, FALSE);
	}
}

/******************************************************************************
 * 
 * ProcessEvents_Sana2()
 * 
 ******************************************************************************/

/******************************************************************************
 * 
 * CheckIfOnline()
 * CheckIfOffline()
 * 
 ******************************************************************************/

VOID CheckIfOnline(VOID)
{
	ULONG events = S2EVENT_ONLINE|S2EVENT_CONNECT;

/*
	S2EVENT_TX |
	S2EVENT_RX |
	S2EVENT_ONLINE |
	S2EVENT_OFFLINE 
	S2EVENT_BUFF |
	S2EVENT_HARDWARE |
	S2EVENT_SOFTWARE |
	S2EVENT_CONFIGCHANGED 
	S2EVENT_CONNECT |
	S2EVENT_DISCONNECT
*/
	set(appMain->LP_StatusBarItem1, MUIA_Lamp_Color, MUIV_Lamp_Color_SendingData);
	set(appMain->LP_StatusBarItem2, MUIA_Lamp_Color, MUIV_Lamp_Color_SendingData);
	
	if (SANA2_OnEvent((struct IOSana2Req *)iOStdReq, events))
	{
		pendingSana2Req = TRUE;
		Delay(25);
	}
}

VOID CheckIfOffline(VOID)
{
	ULONG events = S2EVENT_OFFLINE|S2EVENT_DISCONNECT;

/*
	S2EVENT_TX |
	S2EVENT_RX |
	S2EVENT_ONLINE |
	S2EVENT_OFFLINE 
	S2EVENT_BUFF |
	S2EVENT_HARDWARE |
	S2EVENT_SOFTWARE |
	S2EVENT_CONFIGCHANGED 
	S2EVENT_CONNECT |
	S2EVENT_DISCONNECT
*/
	if (SANA2_OnEvent((struct IOSana2Req *)iOStdReq, events))
	{
		pendingSana2Req = TRUE;
		Delay(25);
	}
}

VOID ProcessEvents_Sana2(VOID)
{
	struct Message * msg;
	
	if (msg = GetMsg(sana2msgPort))
	{
		struct IOSana2Req * ioreq;
		
		if (ioreq = (struct IOSana2Req *)msg)
		{
			if (ioreq->ios2_Req.io_Error == S2ERR_NO_ERROR)
			{
				ULONG events = ioreq->ios2_WireError;
				
				Printf("SANA2 event: 0x%08lx\n", events);
				
				if (events & S2EVENT_ERROR)
				{
					Printf("S2EVENT_ERROR\n");
				}
				
				if (events & S2EVENT_TX)
				{
					Printf("S2EVENT_TX\n");
				}
				
				if (events & S2EVENT_RX)
				{
					Printf("S2EVENT_RX\n");
				}
				
				if (events & S2EVENT_ONLINE)
				{
					Printf("S2EVENT_ONLINE\n");
					set(appMain->LA_StatusBarItem1, MUIA_Text_Contents, MUIX_PH "Online");
					set(appMain->LP_StatusBarItem1, MUIA_Lamp_Color, MUIV_Lamp_Color_Ok);
					isOnline = TRUE;
					CheckIfOffline();
				}
				
				if (events & S2EVENT_OFFLINE)
				{
					Printf("S2EVENT_OFFLINE\n");
					set(appMain->LA_StatusBarItem1, MUIA_Text_Contents, "Offline");
					set(appMain->LP_StatusBarItem1, MUIA_Lamp_Color, MUIV_Lamp_Color_Error);
					isOnline = FALSE;
					CheckIfOnline();
				}
				
				if (events & S2EVENT_BUFF)
				{
					Printf("S2EVENT_BUFF\n");
				}
				
				if (events & S2EVENT_HARDWARE)
				{
					Printf("S2EVENT_HARDWARE\n");
				}
				
				if (events & S2EVENT_SOFTWARE)
				{
					Printf("S2EVENT_SOFTWARE\n");
				}
				
				if (events & S2EVENT_CONFIGCHANGED)
				{
					Printf("S2EVENT_CONFIGCHANGED\n");
				}
				
				if (events & S2EVENT_CONNECT)
				{
					Printf("S2EVENT_CONNECT\n");
					set(appMain->LA_StatusBarItem2, MUIA_Text_Contents, MUIX_PH "Connected");
					set(appMain->LP_StatusBarItem2, MUIA_Lamp_Color, MUIV_Lamp_Color_Ok);
					isConnected = TRUE;
					CheckIfOffline();
				}
				
				if (events & S2EVENT_DISCONNECT)
				{
					Printf("S2EVENT_DISCONNECT\n");
					set(appMain->LA_StatusBarItem2, MUIA_Text_Contents, "Disconnected");
					set(appMain->LP_StatusBarItem2, MUIA_Lamp_Color, MUIV_Lamp_Color_Error);
					isConnected = FALSE;
					CheckIfOnline();
				}
			}
			else
			{
				SANA2_GetError(ioreq);
			}
		}
		
		pendingSana2Req = FALSE;
	}
}

/******************************************************************************
 * 
 * ProcessEvents()
 * 
 ******************************************************************************/

VOID ProcessEvents(VOID)
{
	BOOL running = TRUE;
	
	while (running)
	{
		ULONG signals;
		ULONG id = DoMethod(appMain->App, 
			MUIM_Application_Input, &signals);
		
		switch (id)
		{
		case EVENT_SELECT:
			ProcessEvent_Select();
			break;
		case EVENT_UPDATE:
			ProcessEvent_Update();
			break;
		case EVENT_ONLINE:
			CheckIfOnline();
			
	//		ProcessEvent_Timer_30Sec();
	//		ProcessEvent_Online();
			break;
		case EVENT_OFFLINE:
	//		ProcessEvent_Offline();
			break;
		case EVENT_ABOUT:
			ProcessEvent_About();
			break;
		case EVENT_ABOUT_MUI:
			ProcessEvent_AboutMUI();
			break;
		case EVENT_MUI_SETTINGS:
			ProcessEvent_MUISettings();
			break;
		case EVENT_HIDE:
			ProcessEvent_Hide();
			break;
		case MUIV_Application_ReturnID_Quit:
			running = FALSE;
			break;
		}
		
		if (running && signals)
		{
			ULONG signalTimer = TimerSignal();
			ULONG signalSanaReq = SANA2_Signal(sana2msgPort);
			
			signals = Wait(
				signals | 
				signalTimer |
				signalSanaReq |
				SIGBREAKF_CTRL_C | 
				SIGBREAKF_CTRL_E | 
				SIGBREAKF_CTRL_F);
			
			if (signals & signalSanaReq)
			{
				ProcessEvents_Sana2();
			}
			
			if (signals & signalTimer)
			{
				timer5Sec++;
				timer30Sec++;
				
				ProcessEvent_Timer_1Sec();
				
				if (timer5Sec > 5)
				{
					ProcessEvent_Timer_5Sec();
					timer5Sec = 0;
				}
				
				if (timer30Sec > 30)
				{
				//	ProcessEvent_Timer_30Sec();
					timer30Sec = 0;
				}
				
				TimerSend();
			}
			
			if (signals & SIGBREAKF_CTRL_C)
			{
				break;
			}
			
			if ((signals & SIGBREAKF_CTRL_E) || 
			    (signals & SIGBREAKF_CTRL_F))
			{
				set(appMain->App, MUIA_Application_Iconified, FALSE);
				set(appMain->WI_Main, MUIA_Window_Open, TRUE);
			}
		}
	}
}

/******************************************************************************
 * 
 * CloseLibs()
 * 
 ******************************************************************************/

VOID CloseLibs(VOID)
{
	if (MUIMasterBase)
	{
		CloseLibrary((struct Library *)MUIMasterBase);
	}
}

/******************************************************************************
 * 
 * OpenLibs()
 * 
 ******************************************************************************/

BOOL OpenLibs(VOID)
{
	MUIMasterBase = OpenLibrary("muimaster.library", 19);
	
	if (MUIMasterBase)
	{
		return (TRUE);
	}
	
	CloseLibs();
	
	return (FALSE);
}

/******************************************************************************
 * 
 * main()
 * 
 ******************************************************************************/

ULONG main(ULONG argc, STRPTR * argv)
{
	ULONG result = RETURN_FAIL;
	
	if (OpenLibs())
	{
	    result = RETURN_WARN;
	    
		if (appMain = CreateApp())
		{
			ProcessEvent_Update();
			ProcessEvent_Select();
			
			TimerOpen();
			TimerSend();
			ProcessEvents();
			TimerClose();
			
			MyCloseDevice();
			
			result = RETURN_OK;
		}
		else
		{
			Printf("Error: CreateApp()\n");
		}
		
		DisposeApp(appMain);
		
		CloseLibs();
	}
	else
	{
		Printf("Error: OpenLibs()\n");
	}
	
	return (result);
}

/******************************************************************************
 * 
 * End of file
 * 
 ******************************************************************************/
