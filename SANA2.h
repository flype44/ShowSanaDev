#ifndef __SANA2_H
#define __SANA2_H

#include <exec/types.h>

#define POOLPUDDLESIZE 32768
#define POOLTHRESHSIZE 32768

#define ITERATE_LIST(list, type, node) for (node = (type)((struct List *)(list))->lh_Head; ((struct Node *)node)->ln_Succ; node = (type)((struct Node *)node)->ln_Succ)

#define RECORDCOUNTMAX 16

struct Sana2SpecialStat
{
    ULONG RecordCountMax;
    ULONG RecordCountSupplied;
    struct Sana2SpecialStatRecord Record[RECORDCOUNTMAX];
};

BOOL  SANA2_DeviceQuery(struct IOSana2Req *, struct Sana2DeviceQuery *);
BOOL  SANA2_NSDeviceQuery(struct IOStdReq *, struct NSDeviceQueryResult *);

VOID  SANA2_GetError(struct IOSana2Req *);
BOOL  SANA2_GetCryptTypes(struct IOSana2Req *, APTR);
ULONG SANA2_GetDeviceNames(STRPTR *, ULONG);
BOOL  SANA2_GetGlobalStats(struct IOSana2Req *, struct Sana2DeviceStats *);
BOOL  SANA2_GetHardwareType(struct Sana2DeviceQuery *, STRPTR);
BOOL  SANA2_GetLastStart(struct TimeVal *, STRPTR);
BOOL  SANA2_GetNetworkInfo(struct IOSana2Req *, APTR);
BOOL  SANA2_GetNetworks(struct IOSana2Req *, APTR);
BOOL  SANA2_GetSignalQuality(struct IOSana2Req *, struct Sana2SignalQuality *);
BOOL  SANA2_GetStationAddress(struct IOSana2Req *, STRPTR);
BOOL  SANA2_GetSpecialStats(struct IOSana2Req *, struct Sana2SpecialStat *);

LONG  SANA2_Signal(struct MsgPort * msgPort);
BOOL  SANA2_OnEvent(struct IOSana2Req *, ULONG);

BOOL  SANA2_Online(struct IOSana2Req *);
BOOL  SANA2_Offline(struct IOSana2Req *);
BOOL  SANA2_ConfigInterface(struct IOSana2Req *);
BOOL  SANA2_IsSupported(struct NSDeviceQueryResult *, UWORD);

#endif
