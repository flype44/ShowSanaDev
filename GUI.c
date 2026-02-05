#define MUI_OBSOLETE

#include <dos/dos.h>
#include <exec/exec.h>
#include <intuition/intuition.h>
#include <libraries/gadtools.h>
#include <libraries/mui.h>
#include <mui/Lamp_mcc.h>
#include <mui/NListview_mcc.h>
#include <mui/NFloattext_mcc.h>
#include <proto/muimaster.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <clib/alib_protos.h>

#include "GUI.h"
#include "ShowSanaDev.h"
#include "SDI/SDI_hook.h"

struct Library * MUIMasterBase;

/******************************************************************************
 * 
 * Listview hooks 
 * 
 *****************************************************************************/

const char * MainTextArray[] =
{
	"Box-12345678" NSEP "aa:bb:cc:dd:ee:ff" NSEP MUIX_R "5 GHz" NSEP MUIX_R "100" NSEP MUIX_R "10 dB",
	NULL
};

struct MyEntry {
	STRPTR column0;
	STRPTR column1;
	STRPTR column2;
	STRPTR column3;
	STRPTR column4;
};

HOOKPROTONHNO(ConstructLI_TextFunc, APTR, struct NList_ConstructMessage * ncm)
{
	struct MyEntry * entry = (struct MyEntry *) AllocVec(
		sizeof(struct MyEntry), MEMF_PUBLIC|MEMF_CLEAR);
	
	if (entry)
	{
		char * s = ncm->entry;
		entry->column0 = s;
		while (*s && *s != '|') s++; *s = 0;
		entry->column1 = ++s;
		while (*s && *s != '|') s++; *s = 0;
		entry->column2 = ++s;
		while (*s && *s != '|') s++; *s = 0;
		entry->column3 = ++s;
		while (*s && *s != '|') s++; *s = 0;
		entry->column4 = ++s;
	}
	
	return (entry);
}

HOOKPROTONHNO(DestructLI_TextFunc, void, struct NList_DestructMessage * ndm)
{
	if (ndm->entry) {
		FreeVec((void *)ndm->entry);
	}
}

HOOKPROTONHNO(CompareLI_TextFunc, LONG, struct NList_CompareMessage * ncm)
{
	return (0);
}

HOOKPROTONHNO(DisplayLI_TextFunc, void, struct NList_DisplayMessage * ndm)
{
	struct MyEntry * entry = (struct MyEntry *) ndm->entry;
	
	if (entry) {
		ndm->strings[0] = entry->column0;
		ndm->strings[1] = entry->column1;
		ndm->strings[2] = entry->column2;
		ndm->strings[3] = entry->column3;
		ndm->strings[4] = entry->column4;
	} else {
		ndm->strings[0] = (STRPTR)"SSID";
		ndm->strings[1] = (STRPTR)"BSSID";
		ndm->strings[2] = (STRPTR)"Band";
		ndm->strings[3] = (STRPTR)"Channel";
		ndm->strings[4] = (STRPTR)"Signal";
	}
}

MakeHook(ConstructLI_TextHook, ConstructLI_TextFunc);
MakeHook(DestructLI_TextHook, DestructLI_TextFunc);
MakeHook(CompareLI_TextHook, CompareLI_TextFunc);
MakeHook(DisplayLI_TextHook, DisplayLI_TextFunc);

/******************************************************************************
 * 
 * CreateApp()
 * 
 *****************************************************************************/

struct ObjApp * CreateApp(void)
{
	struct ObjApp * object;

	if (!(object = AllocVec(sizeof(struct ObjApp), MEMF_PUBLIC|MEMF_CLEAR)))
		return NULL;
	
	object->CY_DevicesContent[0] = "No device";
	object->CY_DevicesContent[1] = NULL;
	
	object->STR_GR_Tabs[0] = "General";
	object->STR_GR_Tabs[1] = "Stats";
	object->STR_GR_Tabs[2] = "WiFi";
	object->STR_GR_Tabs[3] = "Networks";
	object->STR_GR_Tabs[4] = NULL;
	
	object->CY_Devices = MakeCycle("CY_Devices", object->CY_DevicesContent);
	object->GR_Devices = GroupObject, 
		MUIA_Frame, MUIV_Frame_Prop,
		MUIA_FrameTitle, "Network Devices",
		MUIA_Group_Spacing, 8, 
		MUIA_Group_HorizSpacing, 8,
		MUIA_Group_VertSpacing, 8,
		MUIA_Group_Columns, 1,
		Child, object->CY_Devices, 
	End;
	
	object->LA_Device            = Label(MUIX_B MUIX_PH "Device name:");
	object->TX_Device            = MakeText();
	object->LA_OpenCnt           = Label("Open count:");
	object->TX_OpenCnt           = MakeText();
	object->LA_Version           = Label("Id string:");
	object->TX_Version           = MakeText();
	object->LA_HardwareType      = Label(MUIX_B MUIX_PH "Hardware type:");
	object->TX_HardwareType      = MakeText();
	object->LA_MTU               = Label("MTU:");
	object->TX_MTU               = MakeText();
	object->LA_AddrFieldSize     = Label("Address size:");
	object->TX_AddrFieldSize     = MakeText();
	object->LA_StationAddress    = Label("MAC address:");
	object->TX_StationAddress    = MakeText();
	object->LA_RawMTU            = Label("Raw MTU:");
	object->TX_RawMTU            = MakeText();
	
	object->LA_SupportedCommands = Label(MUIX_B MUIX_PH "Supported \nSana2 commands:");
	object->LV_SupportedCommands = ListviewObject,
		MUIA_Height, -1,
		MUIA_Weight, 100,
		MUIA_Listview_List, FloattextObject,
			MUIA_Frame, MUIV_Frame_ReadList,
			MUIA_Font, MUIV_Font_Fixed,
			End,
		End;
	
	object->GR_Properties = VirtgroupObject,
		MUIA_Group_HorizSpacing, 8,
		MUIA_Group_VertSpacing, 4,
		MUIA_Group_Columns, 2,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_Device,
		Child, object->TX_Device,
		Child, object->LA_Version,
		Child, object->TX_Version,
		Child, object->LA_OpenCnt,
		Child, object->TX_OpenCnt,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_HardwareType,
		Child, object->TX_HardwareType,
		Child, object->LA_MTU,
		Child, object->TX_MTU,
		Child, object->LA_AddrFieldSize,
		Child, object->TX_AddrFieldSize,
		Child, object->LA_StationAddress,
		Child, object->TX_StationAddress,
		Child, object->LA_RawMTU,
		Child, object->TX_RawMTU,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_SupportedCommands,
		Child, object->LV_SupportedCommands,
		Child, VSpace(0),
		Child, VSpace(0),
	End;
	
	object->GR_Properties = ScrollgroupObject,
		VirtualFrame,
		MUIA_Group_HorizSpacing, 4,
		MUIA_Group_VertSpacing, 4,
		MUIA_Scrollgroup_UseWinBorder, TRUE,
		MUIA_Scrollgroup_FreeHoriz, FALSE,
		MUIA_Scrollgroup_FreeVert, TRUE,
		MUIA_Scrollgroup_Contents, object->GR_Properties,
	End;
	
	object->LA_LastStart        = Label(MUIX_B MUIX_PH "Last start:");
	object->TX_LastStart        = MakeText();
	object->LA_Reconfigurations = Label("Reconfigurations:");
	object->TX_Reconfigurations = MakeText();
	object->LA_Traffic          = Label(MUIX_B MUIX_PH "Packets/second:");
	object->GA_Traffic          = MakeGauge("\033r%ld packets", 100);
	object->LA_PacketsReceived  = Label("Packets received:");
	object->TX_PacketsReceived  = MakeText();
	object->LA_PacketsSent      = Label("Packets sent:");
	object->TX_PacketsSent      = MakeText();
	object->LA_BadData          = Label(MUIX_B MUIX_PH "Bad packets:");
	object->TX_BadData          = MakeText();
	object->LA_BadMulticast     = Label("Bad multicast:");
	object->TX_BadMulticast     = MakeText();
	object->LA_Overruns         = Label("Over runs:");
	object->TX_Overruns         = MakeText();
	object->LA_Underruns        = Label("Under runs:");
	object->TX_Underruns        = MakeText();
	object->LA_UnknownTypes     = Label("Unknown types:");
	object->TX_UnknownTypes     = MakeText();
	object->LA_Retries          = Label("TX/RX retries:");
	object->TX_Retries          = MakeText();
	
	object->GR_Statistics = VirtgroupObject,
		MUIA_Group_Columns, 2,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_LastStart,
		Child, object->TX_LastStart,
		Child, object->LA_Reconfigurations,
		Child, object->TX_Reconfigurations,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_Traffic,
		Child, object->GA_Traffic,
		Child, object->LA_PacketsReceived,
		Child, object->TX_PacketsReceived,
		Child, object->LA_PacketsSent,
		Child, object->TX_PacketsSent,
		Child, VSpace(0),
		Child, VSpace(0),
		Child, object->LA_BadData,
		Child, object->TX_BadData,
		Child, object->LA_BadMulticast,
		Child, object->TX_BadMulticast,
		Child, object->LA_UnknownTypes,
		Child, object->TX_UnknownTypes,
		Child, object->LA_Overruns,
		Child, object->TX_Overruns,
		Child, object->LA_Underruns,
		Child, object->TX_Underruns,
		Child, object->LA_Retries,
		Child, object->TX_Retries,
		Child, VSpace(0),
		Child, VSpace(0),
	End;
	
	object->GR_Statistics = ScrollgroupObject,
		VirtualFrame,
		MUIA_Group_HorizSpacing, 4,
		MUIA_Group_VertSpacing, 4,
		MUIA_Scrollgroup_FreeHoriz, FALSE,
		MUIA_Scrollgroup_FreeVert, TRUE,
		MUIA_Scrollgroup_Contents, object->GR_Statistics,
	End;
	
	object->LA_SSID          = Label(MUIX_B MUIX_PH "SSID:");
	object->TX_SSID          = MakeText();
	object->LA_BSSID         = Label("MAC Address:");
	object->TX_BSSID         = MakeText();
	object->LA_Bandwidth     = Label("Bandwidth:");
	object->TX_Bandwidth     = MakeText();
	object->LA_Channel       = Label(" Network Channel:");
	object->TX_Channel       = MakeText();
	object->LA_CryptTypes    = Label("Crypt. types:");
	object->TX_CryptTypes    = MakeText();
	
	object->LA_SignalQuality = Label(MUIX_B MUIX_PH "Signal quality:");
	object->GA_SignalQuality = MakeGauge("%ld dB", 50);
	object->SC_SignalQuality = ScaleObject, MUIA_Scale_Horiz, TRUE, End;
	object->LA_SignalLevel   = Label("Signal level:");
	object->GA_SignalLevel   = MakeGauge("-%ld dBm", 100);
	object->SC_SignalLevel   = ScaleObject, MUIA_Scale_Horiz, TRUE, End;
	object->LA_NoiseLevel    = Label("Noise level:");
	object->GA_NoiseLevel    = MakeGauge("-%ld dbM", 100);
	object->SC_NoiseLevel    = ScaleObject, MUIA_Scale_Horiz, TRUE, End;
	
	object->GR_Networks = VirtgroupObject,
		MUIA_Group_HorizSpacing, 4,
		MUIA_Group_VertSpacing, 4,
		MUIA_Group_Columns, 2,
		
		Child, VSpace(0),
		Child, VSpace(0),
		
		Child, object->LA_SSID,
		Child, object->TX_SSID,
		Child, object->LA_BSSID,
		Child, object->TX_BSSID,
		Child, object->LA_Bandwidth,
		Child, object->TX_Bandwidth,
		Child, object->LA_Channel,
		Child, object->TX_Channel,
		Child, object->LA_CryptTypes,
		Child, object->TX_CryptTypes,
		
		Child, VSpace(0),
		Child, VSpace(0),
		
		Child, object->LA_SignalQuality,
		Child, object->GA_SignalQuality,
		Child, VSpace(0),
		Child, object->SC_SignalQuality,
		
		Child, object->LA_SignalLevel,
		Child, object->GA_SignalLevel,
		Child, VSpace(0),
		Child, object->SC_SignalLevel,
		
		Child, object->LA_NoiseLevel,
		Child, object->GA_NoiseLevel,
		Child, VSpace(0),
		Child, object->SC_NoiseLevel,
		
		Child, VSpace(0),
		Child, VSpace(0),
	End;
	
	object->GR_Networks = ScrollgroupObject,
		VirtualFrame,
		MUIA_Group_HorizSpacing, 4,
		MUIA_Group_VertSpacing, 4,
		MUIA_Scrollgroup_FreeHoriz, FALSE,
		MUIA_Scrollgroup_FreeVert, TRUE,
		MUIA_Scrollgroup_Contents, object->GR_Networks,
	End;
	
	object->LI_Text = NListObject,
		MUIA_ObjectID, MAKE_ID('N','L','V','1'),
		MUIA_NList_DefaultObjectOnClick, TRUE,
		MUIA_NList_MultiSelect, MUIV_NList_MultiSelect_None,
		MUIA_NList_DisplayHook2, &DisplayLI_TextHook,
		MUIA_NList_CompareHook2, &CompareLI_TextHook,
		MUIA_NList_ConstructHook2, &ConstructLI_TextHook,
		MUIA_NList_DestructHook2, &DestructLI_TextHook,
		MUIA_NList_Format, "BAR W=100,BAR W=0,BAR W=0,BAR W=0,BAR W=0",
		MUIA_NList_SourceArray, MainTextArray,
		MUIA_NList_AutoVisible, TRUE,
		MUIA_NList_TitleSeparator, TRUE,
		MUIA_NList_Title, TRUE,
		MUIA_NList_EntryValueDependent, TRUE,
		MUIA_NList_MinColSortable, 0,
		MUIA_NList_Imports, MUIV_NList_Imports_All,
		MUIA_NList_Exports, MUIV_NList_Exports_All,
	End;
    
	object->LV_Text = NListviewObject,
		MUIA_NListview_NList, object->LI_Text,
	End;

	object->GR_List = GroupObject,
		Child, object->LV_Text,
	End;

	object->GR_Tabs = RegisterObject,
		MUIA_Register_Titles, object->STR_GR_Tabs,
		MUIA_HelpNode, "GR_Tabs",
		Child, object->GR_Properties,
		Child, object->GR_Statistics,
		Child, object->GR_Networks,
		Child, object->GR_List,
	End;

	object->BT_Update = SimpleButton("_Update");
	object->BT_Online = SimpleButton("_Online");
	object->BT_Offline = SimpleButton("Offline");
	object->BT_Hide = SimpleButton("_Hide");
	object->BT_Quit = SimpleButton("_Quit");

	object->GR_Controls = GroupObject,
		MUIA_HelpNode, "GR_Controls",
		MUIA_Group_Horiz, TRUE,
		Child, object->BT_Update,
		Child, object->BT_Online,
		Child, object->BT_Offline,
		Child, object->BT_Hide,
		Child, object->BT_Quit,
	End;
	
	object->LP_StatusBarItem1 = LampObject,
      MUIA_Lamp_Type, MUIV_Lamp_Type_Huge,
      MUIA_Lamp_Color, MUIV_Lamp_Color_Error,
    End;
    
	object->LP_StatusBarItem2 = LampObject,
      MUIA_Lamp_Type, MUIV_Lamp_Type_Huge,
      MUIA_Lamp_Color, MUIV_Lamp_Color_Error,
    End;
    
	object->LA_StatusBarItem1 = MakeStatusBarItem(MUIX_PH "Offline", 0);
	object->LA_StatusBarItem2 = MakeStatusBarItem(MUIX_PH "Disconnected", 0);
	object->LA_StatusBarItem3 = MakeStatusBarItem("...", 100);
	
	object->GR_StatusBar = GroupObject,
		MUIA_Group_Horiz, TRUE,
		Child, MakeVBar(),
		Child, object->LP_StatusBarItem1,
		Child, object->LA_StatusBarItem1,
		Child, MakeVBar(),
		Child, object->LP_StatusBarItem2,
		Child, object->LA_StatusBarItem2,
		Child, MakeVBar(),
		Child, object->LA_StatusBarItem3,
		Child, MakeVBar(),
	End;

	object->GR_Main = GroupObject,
		MUIA_Group_SameWidth, TRUE,
	//	Child, object->LA_Title,
		Child, object->GR_Devices,
		Child, object->GR_Tabs,
		Child, object->GR_Controls,
		Child, MakeHBar(),
		Child, object->GR_StatusBar,
	End;

	object->WI_Main = WindowObject,
		MUIA_Window_Title, APP_TITLE,
		MUIA_Window_ID, MAKE_ID('0', 'W', 'I', 'N'),
		WindowContents, object->GR_Main,
	End;

	object->MN_Update            = MakeMenuItem("Update", "U");
	object->MN_Online            = MakeMenuItem("Online...", "O");
	object->MN_Offline           = MakeMenuItem("Offline...", "C");
	object->MN_Hide              = MakeMenuItem("Hide", "H");
	object->MN_BarLabel_Settings = MakeMenuBar();
	object->MN_MUISettings       = MakeMenuItem("MUI Settings", NULL);
	object->MN_BarLabel_About    = MakeMenuBar();
	object->MN_About             = MakeMenuItem("About", "?");
	object->MN_AboutMUI          = MakeMenuItem("About MUI", NULL);
	object->MN_BarLabel_Quit     = MakeMenuBar();
	object->MN_Quit              = MakeMenuItem("Quit", "Q");

	object->MN_Project = MenuitemObject,
		MUIA_Menuitem_Title, "Project",
		MUIA_Family_Child, object->MN_Update,
		MUIA_Family_Child, object->MN_Online,
		MUIA_Family_Child, object->MN_Offline,
		MUIA_Family_Child, object->MN_Hide,
		MUIA_Family_Child, object->MN_BarLabel_Settings,
		MUIA_Family_Child, object->MN_MUISettings,
		MUIA_Family_Child, object->MN_BarLabel_About,
		MUIA_Family_Child, object->MN_About,
		MUIA_Family_Child, object->MN_AboutMUI,
		MUIA_Family_Child, object->MN_BarLabel_Quit,
		MUIA_Family_Child, object->MN_Quit,
	End;

	object->MN_Main = MenustripObject,
		MUIA_Family_Child, object->MN_Project,
	End;

	object->App = ApplicationObject,
		MUIA_Application_Author, APP_AUTHOR,
		MUIA_Application_Menustrip, object->MN_Main,
		MUIA_Application_Base, APP_BASE,
		MUIA_Application_Title, APP_TITLE,
		MUIA_Application_Version, APP_VERSION,
		MUIA_Application_Copyright, APP_COPYRIGHT,
		MUIA_Application_Description, APP_DESCRIPTION,
		SubWindow, object->WI_Main,
	End;
	
	if (!object->App)
	{
		FreeVec(object);
		return NULL;
	}
	
	MenuItemTrigger(MN_About,       EVENT_ABOUT);
	MenuItemTrigger(MN_AboutMUI,    EVENT_ABOUT_MUI);
	MenuItemTrigger(MN_MUISettings, EVENT_MUI_SETTINGS);
	MenuItemTrigger(MN_Update,      EVENT_UPDATE);
	MenuItemTrigger(MN_Online,      EVENT_ONLINE);
	MenuItemTrigger(MN_Offline,     EVENT_OFFLINE);
	MenuItemTrigger(MN_Hide,        EVENT_HIDE);
	MenuItemTrigger(MN_Quit,        MUIV_Application_ReturnID_Quit);
	
	CycleChanged(CY_Devices,  EVENT_SELECT);
	ButtonPressed(BT_Update,  EVENT_UPDATE);
	ButtonPressed(BT_Online,  EVENT_ONLINE);
	ButtonPressed(BT_Offline, EVENT_OFFLINE);
	ButtonPressed(BT_Hide,    EVENT_HIDE);
	ButtonPressed(BT_Quit,    MUIV_Application_ReturnID_Quit);
	
	DoMethod(object->App,
		MUIM_Notify, MUIA_Application_Iconified, TRUE,
		object->App, 3, MUIM_Set, MUIA_Application_Sleep, TRUE);

	DoMethod(object->App,
		MUIM_Notify, MUIA_Application_Iconified, FALSE,
		object->App, 3, MUIM_Set, MUIA_Application_Sleep, FALSE);

	DoMethod(object->WI_Main,
		MUIM_Window_SetCycleChain, object->CY_Devices,
		object->GR_Tabs,
		object->GR_Properties,
		object->GR_Statistics,
		object->GR_Controls,
		object->BT_Update,
		object->BT_Hide,
		object->BT_Quit,
		0);

	set(object->WI_Main, MUIA_Window_Open, TRUE);

	return object;
}

/******************************************************************************
 * 
 * DisposeApp()
 * 
 *****************************************************************************/

void DisposeApp(struct ObjApp * object)
{
	if (object)
	{
		MUI_DisposeObject(object->App);
		FreeVec(object);
		object = NULL;
	}
}

/******************************************************************************
 * 
 * End of file
 * 
 *****************************************************************************/
