#ifndef OV004_SDK_H
#define OV004_SDK_H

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

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern u64 func_02092fc8(void);                                         /* OS_GetTick */
extern void func_02091680(u32 milliseconds);                            /* OS_Sleep */
extern int func_02091590(void);                                         /* OS_IsThreadAvailable */
extern void func_02091c3c(OSThread *thread, void (*function)(void *), void *arg, void *stack, u32 stackSize, u32 priority);     /* OS_CreateThread */
extern void func_020918f0(OSThread *thread);                            /* OS_WakeupThreadDirect */
extern void func_02091a0c(OSThread *thread);                            /* OS_JoinThread */
extern int func_020919f8(OSThread *thread);                             /* OS_IsThreadTerminated */
extern void func_020926d0(OSMutex *mutex);                              /* OS_LockMutex */
extern void func_02092660(OSMutex *mutex);                              /* OS_UnlockMutex */
extern void func_0209252c(OSMessageQueue *queue, u32 *messages, int count);     /* OS_InitMessageQueue */
extern int func_02092484(OSMessageQueue *queue, void *message, int flags);      /* OS_SendMessage */
extern int func_020923d8(OSMessageQueue *queue, u32 *message, int flags);       /* OS_ReceiveMessage */
extern void func_02093524(OSAlarm *alarm);                              /* OS_CreateAlarm */
extern void func_0209336c(OSAlarm *alarm, u64 delay, void (*handler)(void *), void *arg);       /* OS_SetAlarm */
extern void func_020933bc(OSAlarm *alarm);                              /* OS_CancelAlarm */
extern void func_02093a20(u8 *mac);                                     /* OS_GetMacAddress */

/* The memory. */
extern void Copy32(const void *src, void *dst, int n);                  /* MI_CpuCopy32 */
extern void func_02094398(int value, void *dst, u32 n);                 /* MIi_CpuClear16 */
extern void func_020943b0(const void *src, void *dst, u32 n);           /* MIi_CpuCopy16 */
extern void func_02094500(void *dst, u8 value, u32 n);                  /* MI_CpuFill8 */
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

extern const u8 data_020bed88[6];                                       /* WCM_Bssid_Any */
extern const u8 data_020bed90[0x20];                                    /* WCM_Essid_Any */
extern int func_0207c198(void *work, int size);                         /* WCM_Init */
extern int func_0207c124(void);                                         /* WCM_Finish */
extern int func_0207beec(WCMConfig *config, void (*handler)(s16 *answer));      /* WCM_StartupAsync */
extern int func_0207bde0(void);                                         /* WCM_CleanupAsync */
extern int func_0207bda8(const u8 *bssid, const u8 *name, u32 option);  /* WCM_SearchAsync */
extern int func_0207b8d8(WMBssDesc *desc, void *wepKey, u32 option);    /* WCM_ConnectAsync */
extern int func_0207b7a0(void);                                         /* WCM_DisconnectAsync */
extern int func_0207c6e8(int locked);                                   /* WCM_LockApList */
extern int func_0207c784(void);                                         /* WCM_CountApList */
extern WMBssDesc *func_0207c670(u16 index);                             /* WCM_PointApList */

#endif
