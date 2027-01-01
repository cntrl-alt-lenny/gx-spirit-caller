#ifndef OV004_SDK_H
#define OV004_SDK_H

#include "game/wireless_connect.h"
#include "game/thread_sleep.h"
#include "game/alarm_ops.h"
#include "game/network_tables.h"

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
#include "game/alarm.h"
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

/* The wireless manager. A request returns WCM_RESULT_STARTED when it is under way. */
#include "game/library_objects.h"

typedef WcmBssDesc ClientNetwork;

/* How far the driver of a client has come: gOv004_AossDriverState, gOv004_WarpDriverState. The
 * even ones from 2 on wait for an answer of the wireless manager. */
enum {
    DRIVER_OFF,
    DRIVER_READY,           /* initialised, not started */
    DRIVER_ENDING,
    DRIVER_IDLE,
    DRIVER_BECOMING_IDLE,
    DRIVER_SCANNING,
    DRIVER_STARTING_SCAN,
    DRIVER_JOINED,
    DRIVER_JOINING
};

/* What the driver of a client tells its functions. 0 is no message. */
enum {
    DRIVER_MESSAGE_UNKNOWN = 1,         /* the manager sent an unknown notice */
    DRIVER_MESSAGE_REQUEST_FAILED,
    DRIVER_MESSAGE_TERMINATED,
    DRIVER_MESSAGE_SCAN_ROUND,
    DRIVER_MESSAGE_FOUND,               /* the scan has a result */
    DRIVER_MESSAGE_STARTED,
    DRIVER_MESSAGE_SCAN_STARTED = 8,
    DRIVER_MESSAGE_SCAN_FAILED,
    DRIVER_MESSAGE_SCAN_ENDED,
    DRIVER_MESSAGE_SCAN_NOT_ENDED,
    DRIVER_MESSAGE_JOINED,
    DRIVER_MESSAGE_JOIN_FAILED,
    DRIVER_MESSAGE_LEFT,
    DRIVER_MESSAGE_NOT_LEFT,
    DRIVER_MESSAGE_JOIN_ALARM = 18,     /* not from the driver: the time to join is over */
    DRIVER_MESSAGE_SCAN_ALARM,          /* not from the driver: the time to scan is over */
    DRIVER_MESSAGE_CLOSED
};

extern int WCM_LockApList(int new_val);
extern int WCM_CountApList(void);
extern struct WcmBssDesc *WCM_PointApList(u16 index);

#endif
