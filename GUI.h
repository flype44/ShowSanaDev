#ifndef __GUI_H
#define __GUI_H

#include <exec/types.h>
#include <libraries/mui.h>

#ifndef IPTR
#define IPTR APTR
#endif

#ifndef MAKE_ID
#define MAKE_ID(a,b,c,d) ((ULONG) (a)<<24 | (ULONG) (b)<<16 | (ULONG) (c)<<8 | (ULONG) (d))
#endif

#define NSEP "|"

#define MakeHBar() (RectangleObject, \
	MUIA_Frame, MUIV_Frame_None, \
	MUIA_Rectangle_HBar, TRUE, \
	MUIA_Weight, 0, \
	End)

#define MakeVBar() (RectangleObject, \
	MUIA_Frame, MUIV_Frame_None, \
	MUIA_Rectangle_VBar, TRUE, \
	MUIA_Weight, 0, \
	End)

//	MUIA_Background, MUII_GroupBack,
#define MakeStatusBarItem(a, b) (TextObject, \
	MUIA_Text_Contents, a, \
	MUIA_Weight, b, \
	End)

#define MakeMenuBar() (MUI_MakeObject(MUIO_Menuitem, \
	NM_BARLABEL, 0, 0, 0))

#define MakeMenuItem(a, b) (MenuitemObject, \
	MUIA_Menuitem_Title, a, \
	MUIA_Menuitem_Shortcut, b, End)

#define MakeCycle(a, b) (CycleObject, \
	MUIA_HelpNode, a, \
	MUIA_Frame, MUIV_Frame_Button, \
	MUIA_Cycle_Entries, b, End)

#define MakeGauge(a, b) (GaugeObject, \
	GaugeFrame, \
	MUIA_FixHeight, 10, \
	MUIA_Gauge_Divide, 1, \
	MUIA_Gauge_Horiz, TRUE, \
	MUIA_Gauge_InfoText, a, \
	MUIA_Gauge_Max, b, End)

#define MakeText() (TextObject, \
	MUIA_Background, MUII_TextBack, \
	MUIA_Frame, MUIV_Frame_Text, \
	MUIA_Text_SetMin, TRUE, End)

#define ButtonPressed(a, b) DoMethod(object->a, \
	MUIM_Notify, MUIA_Pressed, FALSE, \
	object->App, 2, MUIM_Application_ReturnID, b)

#define CycleChanged(a, b) DoMethod(object->a, \
	MUIM_Notify, MUIA_Cycle_Active, MUIV_EveryTime, \
	object->App, 2, MUIM_Application_ReturnID, b)

#define MenuItemTrigger(a, b) DoMethod(object->a, \
	MUIM_Notify, MUIA_Menuitem_Trigger, MUIV_EveryTime, \
	object->App, 2, MUIM_Application_ReturnID, b)

typedef enum
{
	EVENT_ABOUT = 100,
	EVENT_ABOUT_MUI,
	EVENT_SELECT,
	EVENT_UPDATE,
	EVENT_ONLINE,
	EVENT_OFFLINE,
	EVENT_HIDE,
	EVENT_MUI_SETTINGS,
	EVENT_QUIT
} ProcessEvent_t;

struct ObjApp
{
	APTR	App;
	ULONG	NoiseLevel;
	ULONG	SignalLevel;
	ULONG	SignalQuality;
	ULONG	Traffic;
	LONG	TrafficMax;
	
	APTR	MN_Main;
	APTR	MN_Project;
	APTR	MN_Update;
	APTR	MN_Online;
	APTR	MN_Offline;
	APTR	MN_Hide;
	APTR	MN_BarLabel_Settings;
	APTR	MN_MUISettings;
	APTR	MN_BarLabel_About;
	APTR	MN_About;
	APTR	MN_AboutMUI;
	APTR	MN_BarLabel_Quit;
	APTR	MN_Quit;
	
	APTR	WI_Main;
	APTR	LA_Title;
	APTR	CY_Devices;
	APTR	GR_Devices;
	APTR	GR_Main;
	APTR	GR_Tabs;
	
	APTR	GR_Properties;
	APTR	LA_Device;
	APTR	TX_Device;
	APTR	LA_OpenCnt;
	APTR	TX_OpenCnt;
	APTR	LA_Version;
	APTR	TX_Version;
	APTR	LA_HardwareType;
	APTR	TX_HardwareType;
	APTR	LA_MTU;
	APTR	TX_MTU;
	APTR	LA_RawMTU;
	APTR	TX_RawMTU;
	APTR	LA_AddrFieldSize;
	APTR	TX_AddrFieldSize;
	APTR	LA_StationAddress;
	APTR	TX_StationAddress;
	APTR	LA_SupportedCommands;
	APTR	LV_SupportedCommands;
	
	APTR	GR_Statistics;
	APTR	LA_LastStart;
	APTR	TX_LastStart;
	APTR	LA_PacketsReceived;
	APTR	TX_PacketsReceived;
	APTR	LA_PacketsSent;
	APTR	TX_PacketsSent;
	APTR	LA_BadData;
	APTR	TX_BadData;
	APTR	LA_BadMulticast;
	APTR	TX_BadMulticast;
	APTR	LA_Overruns;
	APTR	TX_Overruns;
	APTR	LA_Underruns;
	APTR	TX_Underruns;
	APTR	LA_UnknownTypes;
	APTR	TX_UnknownTypes;
	APTR	LA_Retries;
	APTR	TX_Retries;
	APTR	LA_Reconfigurations;
	APTR	TX_Reconfigurations;
	APTR	LA_Traffic;
	APTR	GA_Traffic;
	
	APTR	GR_Networks;
	APTR	LA_SSID;
	APTR	TX_SSID;
	APTR	LA_BSSID;
	APTR	TX_BSSID;
	APTR	LA_Bandwidth;
	APTR	TX_Bandwidth;
	APTR	LA_Channel;
	APTR	TX_Channel;
	APTR	LA_CryptTypes;
	APTR	TX_CryptTypes;
	APTR	LA_SignalLevel;
	APTR	GA_SignalLevel;
	APTR	SC_SignalLevel;
	APTR	LA_NoiseLevel;
	APTR	GA_NoiseLevel;
	APTR	SC_NoiseLevel;
	APTR	LA_SignalQuality;
	APTR	GA_SignalQuality;
	APTR	SC_SignalQuality;

	APTR	GR_List;
	APTR	LI_Text;
	APTR	LV_Text;
	
	APTR	GR_Controls;
	APTR	BT_Update;
	APTR	BT_Online;
	APTR	BT_Offline;
	APTR	BT_Hide;
	APTR	BT_Quit;
	APTR	BT_Reload;
	
	APTR	GR_StatusBar;
	APTR	LP_StatusBarItem1;
	APTR	LA_StatusBarItem1;
	APTR	LP_StatusBarItem2;
	APTR	LA_StatusBarItem2;
	APTR	LA_StatusBarItem3;
	
	UBYTE	STR_TX_Title[128];
	UBYTE	STR_TX_Device[128];
	UBYTE	STR_TX_OpenCnt[128];
	UBYTE	STR_TX_Version[128];
	UBYTE	STR_TX_HardwareType[128];
	UBYTE	STR_TX_MTU[128];
	UBYTE	STR_TX_RawMTU[128];
	UBYTE	STR_TX_AddrFieldSize[128];
	UBYTE	STR_TX_StationAddress[128];
	
	UBYTE	STR_TX_SSID[128];
	UBYTE	STR_TX_BSSID[128];
	UBYTE	STR_TX_Bandwidth[128];
	UBYTE	STR_TX_Channel[128];
	UBYTE	STR_TX_CryptTypes[512];
	
	UBYTE	STR_TX_LastStart[128];
	UBYTE	STR_TX_PacketsReceived[128];
	UBYTE	STR_TX_PacketsSent[128];
	UBYTE	STR_TX_BadData[128];
	UBYTE	STR_TX_BadMulticast[128];
	UBYTE	STR_TX_Overruns[128];
	UBYTE	STR_TX_Underruns[128];
	UBYTE	STR_TX_UnknownTypes[128];
	UBYTE	STR_TX_Retries[128];
	UBYTE	STR_TX_Reconfigurations[128];
	UBYTE	STR_TX_SupportedCommands[2048];
	
	CONST_STRPTR	CY_DevicesContent[8];
	CONST_STRPTR	STR_GR_Tabs[5];
};

extern struct ObjApp * CreateApp(void);
extern void DisposeApp(struct ObjApp *);

#endif
