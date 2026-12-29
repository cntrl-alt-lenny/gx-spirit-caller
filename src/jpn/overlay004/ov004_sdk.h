#ifndef OV004_SDK_H
#define OV004_SDK_H

#include "../game/wireless_connect.h"
#include "../game/thread_sleep.h"
#include "../game/alarm_ops.h"
#include "../game/network_tables.h"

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
typedef struct OSThread ClientThread;
typedef struct OSMutex SocketLock;
typedef struct OSMessageQueue ClientQueue;
#include "../game/alarm.h"
typedef Alarm ClientTimer;

/* Convert a delay in milliseconds to ticks. */
#define MS_TO_TICKS(ms) ((u64)(33514 * (u64)(ms) / 64))

extern void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *),
                        void *arg);
/* Reads the console address. */
extern void OS_GetMacAddress(u8 *dst);

/* The memory. */
/* Copies n bytes. */
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 n);

/* The first multiple of n after an object of the given size. */
#define ALIGN_AFTER(p, size, n) (((u32)(p) + ((size) + (n) - 1)) & ~((n) - 1))

/* The wireless manager. A request returns 3 when it is under way. */
#include "../game/wcm_records.h"

typedef WcmBssDesc ClientNetwork;

extern int WCM_LockApList(int new_val);
extern int WCM_CountApList(void);
extern struct WcmBssDesc *WCM_PointApList(u16 index);

#endif
