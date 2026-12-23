#ifndef OV004_SDK_H
#define OV004_SDK_H

#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

/* The parts of the Nitro SDK that the two Thumb clients of overlay 004 use
 * (ov004_aoss.h and ov004_warp.h). The comments give the SDK's own names. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

/* The system. */
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;
typedef struct OSMessageQueue OSMessageQueue;
typedef struct {
    u8 state[0x2c];
} OSAlarm;

/* OS_MilliSecondsToTicks. */
#define MS_TO_TICKS(ms) ((u64)(33514 * (u64)(ms) / 64))

extern void func_02091768(u32 milliseconds);                            /* OS_Sleep */
extern int OS_IsThreadAvailable(void);                                         /* OS_IsThreadAvailable */
extern void OS_CreateAlarm(OSAlarm *alarm);                              /* OS_CreateAlarm */
extern void OS_SetAlarm(OSAlarm *alarm, u64 delay, void (*handler)(void *), void *arg);       /* OS_SetAlarm */
extern void func_020933bc(OSAlarm *alarm);                              /* OS_CancelAlarm */
extern void func_02093a20(u8 *mac);                                     /* OS_GetMacAddress */

/* The memory. */
extern void func_02094688(const void *src, void *dst, u32 n);           /* MI_CpuCopy8 */

/* The first multiple of n after an object of the given size. */
#define ALIGN_AFTER(p, size, n) (((u32)(p) + ((size) + (n) - 1)) & ~((n) - 1))

/* The wireless manager. A request returns 3 when it is under way. */
/* One network as the hardware found it. */
typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[6];
    u16 nameLength;
    u8 name[0x20];
    u16 capabilities;
    u16 basicRates;
    u16 supportedRates;
    u16 beaconPeriod;
    u16 dtimPeriod;
    u16 channel;
    u8 unk38[0x88];
} WMBssDesc;

/* The memory handed to the manager. */
typedef struct {
    int dma;
    void *buffer;
    int size;
    int bufferMode;
} WCMConfig;

extern const u8 data_020bee7c[6];                                       /* WCM_Bssid_Any */
extern const u8 data_020bee84[0x20];                                    /* WCM_Essid_Any */
extern int WCM_Init(void *work, int size);                         /* WCM_Init */
extern int WCM_Finish(void);                                         /* WCM_Finish */
extern int WCM_StartupAsync(WCMConfig *config, void (*handler)(s16 *answer));      /* WCM_StartupAsync */
extern int WCM_CleanupAsync(void);                                         /* WCM_CleanupAsync */
extern int WCM_SearchAsync(const u8 *bssid, const u8 *name, u32 option);  /* WCM_SearchAsync */
extern int WCM_ConnectAsync(WMBssDesc *desc, void *wepKey, u32 option);    /* WCM_ConnectAsync */
extern int WCM_DisconnectAsync(void);                                         /* WCM_DisconnectAsync */
extern int WCM_LockApList(int locked);                                   /* WCM_LockApList */
extern int WCM_CountApList(void);                                         /* WCM_CountApList */
extern WMBssDesc *WCM_PointApList(u16 index);                             /* WCM_PointApList */

#endif
