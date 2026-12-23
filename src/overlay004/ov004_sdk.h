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
extern u64 func_020930b0(void);                                         /* OS_GetTick */
extern void func_02091768(u32 milliseconds);                            /* OS_Sleep */
extern int func_02091678(void);                                         /* OS_IsThreadAvailable */
extern void func_02091d24(OSThread *thread, void (*function)(void *), void *arg, void *stack, u32 stackSize, u32 priority);     /* OS_CreateThread */
extern void func_020919d8(OSThread *thread);                            /* OS_WakeupThreadDirect */
extern void func_02091af4(OSThread *thread);                            /* OS_JoinThread */
extern int func_02091ae0(OSThread *thread);                             /* OS_IsThreadTerminated */
extern void func_020927b8(OSMutex *mutex);                              /* OS_LockMutex */
extern void func_02092748(OSMutex *mutex);                              /* OS_UnlockMutex */
extern void func_02092614(OSMessageQueue *queue, u32 *messages, int count);     /* OS_InitMessageQueue */
extern int func_0209256c(OSMessageQueue *queue, void *message, int flags);      /* OS_SendMessage */
extern int func_020924c0(OSMessageQueue *queue, u32 *message, int flags);       /* OS_ReceiveMessage */
extern void func_0209360c(OSAlarm *alarm);                              /* OS_CreateAlarm */
extern void func_02093454(OSAlarm *alarm, u64 delay, void (*handler)(void *), void *arg);       /* OS_SetAlarm */
extern void func_020933bc(OSAlarm *alarm);                              /* OS_CancelAlarm */
extern void func_02093a20(u8 *mac);                                     /* OS_GetMacAddress */

/* The memory. */
extern void Copy32(const void *src, void *dst, int n);                  /* MI_CpuCopy32 */
extern void func_0209448c(int value, void *dst, u32 n);                 /* MIi_CpuClear16 */
extern void func_020944a4(const void *src, void *dst, u32 n);           /* MIi_CpuCopy16 */
extern void func_020945f4(void *dst, u8 value, u32 n);                  /* MI_CpuFill8 */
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
extern int func_0207c280(void *work, int size);                         /* WCM_Init */
extern int func_0207c20c(void);                                         /* WCM_Finish */
extern int func_0207bfd4(WCMConfig *config, void (*handler)(s16 *answer));      /* WCM_StartupAsync */
extern int func_0207bec8(void);                                         /* WCM_CleanupAsync */
extern int func_0207be90(const u8 *bssid, const u8 *name, u32 option);  /* WCM_SearchAsync */
extern int func_0207b9c0(WMBssDesc *desc, void *wepKey, u32 option);    /* WCM_ConnectAsync */
extern int func_0207b888(void);                                         /* WCM_DisconnectAsync */
extern int func_0207c7d0(int locked);                                   /* WCM_LockApList */
extern int func_0207c86c(void);                                         /* WCM_CountApList */
extern WMBssDesc *func_0207c758(u16 index);                             /* WCM_PointApList */

#endif
