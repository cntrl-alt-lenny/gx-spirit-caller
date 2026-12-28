#ifndef OV004_SDK_H
#define OV004_SDK_H

#include "game/socket_address.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

/* Main program services used by the AOSS and WARPSTAR clients. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;

/* The system. */
typedef struct ClientThread ClientThread;
typedef struct SocketLock SocketLock;
typedef struct ClientQueue ClientQueue;
#include "../game/alarm.h"
typedef Alarm ClientTimer;

/* Convert a delay in milliseconds to ticks. */
#define MS_TO_TICKS(ms) ((u64)(33514 * (u64)(ms) / 64))

/* Waits for the given delay. */
extern void OS_Sleep(u32 delay);
extern int OS_IsThreadAvailable(void);
extern void OS_CreateAlarm(Alarm *alarm);
extern void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *),
                        void *arg);
/* Cancels a pending alarm. */
extern void Os_CancelAlarm(Alarm *alarm);
/* Reads the console address. */
extern void OS_GetMacAddress(u8 *dst);

/* The memory. */
/* Copies n bytes. */
extern void func_02094688(const void *src, void *dst, u32 n);

/* The first multiple of n after an object of the given size. */
#define ALIGN_AFTER(p, size, n) (((u32)(p) + ((size) + (n) - 1)) & ~((n) - 1))

/* The wireless manager. A request returns 3 when it is under way. */
#include "../game/wcm_records.h"

typedef WcmBssDesc ClientNetwork;

/* Default address and name when the caller supplies no filter. */
extern const u8 gWcmAnyBssid[6];
extern const u8 gWcmAnyNetworkName[0x20];
extern int WCM_Init(void *buffer, unsigned int size);
extern int WCM_Finish(void);
extern int WCM_CleanupAsync(void);
extern int WCM_SearchAsync(const u8 *bssid, const u8 *name, u32 options);
/* A ClientNetwork, and the key as WCM_ConnectAsync.legacy.c has it. */
extern int WCM_ConnectAsync(struct WcmBssDesc *bssDesc, struct WepOptions *wep, u32 flags);
extern int WCM_DisconnectAsync(void);
extern int WCM_LockApList(int new_val);
extern int WCM_CountApList(void);
extern struct WcmBssDesc *WCM_PointApList(u16 index);

#endif
