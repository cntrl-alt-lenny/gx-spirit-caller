#include "../game/socket_callbacks.h"

#include <nitro/os_time.h>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct {
    char pad[0x64];
    u32 flag;
} ctx_020919d8_t;

typedef void (*Callback)(void *);
typedef struct CpsSettings {
    int mode; /* 1 when the address is set by hand, 0 with DHCP */
    void *(*alloc)(unsigned int size);
    void (*free)(void *block);
    void (*notify)(void); /* 0x0c */
    int (*linkIsOn)(void);
    unsigned long long seed; /* 0x14: of the random numbers; 0 takes the tick count */
    void *receiveBuffer;
    unsigned int receiveBufferSize; /* 0x20 */
    unsigned int mss;
    int requestedIpAddress; /* 0x28: asked of the DHCP server */
    int pollSleepTime;
} CpsSettings;

typedef struct {
    u64 seed, multiplier, increment;
} Random;

extern Random gCpsRandom;
extern void *(*gCpsAlloc)(u32);
extern void (*gCpsNotify)(void);
extern int (*gCpsLinkIsOnFunc)(void);
extern int gCpsStartMode, gDhcpRequestedIpAddress, gCpsPollSleepTime;
extern unsigned char *gCPS_ReceiveBuffer;
/* Ring-buffer size, read offset and write offset: shared between threads and
 * declared as in put_in_buffer, which re-reads them. */
extern volatile unsigned int gCpsReceiveBufferSize, gCpsReceiveReadOffset, gCpsReceiveWriteOffset;
extern unsigned short gCpsMss, gCpsLastLocalPort;
extern unsigned char gOwnMacAddress[], gCpsIpConflict;

typedef struct OSThread OSThread;
extern OSThread gCpsTcpipThread, gCpsMaintenanceThread;
extern int gCpsSslRandomSeeded[], gCpsTcpipThreadStack[];
extern int gCPS_ThreadPriority;
extern void func_02000b60(void *unused0);
/* Empty fallback shared by the callback slots, defined without a prototype. */
extern void empty_func();
extern int default_link_is_on(void);
extern void OS_GetMacAddress(unsigned char *);
extern void tcpip(void);
extern void CPS_RunNetworkMaintenance(void);
extern void OS_CreateThread(OSThread *thread, void (*entry)(), void *arg, void *stackTop,
        int stackSize, int priority);
extern void OS_WakeupThreadDirect(ctx_020919d8_t *thread);

static inline void initRandom(Random *r, u64 seed) {
    r->seed = seed;
    r->multiplier = 0x5d588b656c078965ULL;
    r->increment = 0x269ec3;
}

static inline u32 randomBelow(Random *r, u32 max) {
    r->seed = r->multiplier * r->seed + r->increment;
    return (u32)(((r->seed >> 32) * max) >> 32);
}

void CPS_Startup(CpsSettings *p) {
    func_02000b60((void *)0x02000bec);
    if (p->seed) {
        initRandom(&gCpsRandom, p->seed);
    } else {
        initRandom(&gCpsRandom, OS_GetTick());
    }
    if (p->alloc && p->free) {
        gCpsAlloc = p->alloc;
        gCpsFree = p->free;
    } else {
        gCpsAlloc = (void *(*)(u32)) empty_func;
        gCpsFree = empty_func;
    }
    gCpsStartMode = p->mode;
    if (p->mss) {
        gCpsMss = p->mss;
    } else {
        gCpsMss = 0x5b4;
    }
    gDhcpRequestedIpAddress = p->requestedIpAddress;
    gCpsPollSleepTime = p->pollSleepTime;
    if (p->notify) {
        gCpsNotify = p->notify;
    } else {
        gCpsNotify = empty_func;
    }
    if (p->linkIsOn) {
        gCpsLinkIsOnFunc = p->linkIsOn;
    } else {
        gCpsLinkIsOnFunc = default_link_is_on;
    }
    gCPS_ReceiveBuffer = p->receiveBuffer;
    gCpsReceiveBufferSize = p->receiveBufferSize;
    gCpsReceiveReadOffset = 0;
    gCpsReceiveWriteOffset = 0;
    gCpsRandom.seed = gCpsRandom.multiplier * gCpsRandom.seed + gCpsRandom.increment;
    gCpsLastLocalPort = (u32)(((gCpsRandom.seed >> 32) * 0xf88) >> 32) + 0x400;
    OS_GetMacAddress(gOwnMacAddress);
    gCpsIpConflict = 0;
    OS_CreateThread(&gCpsTcpipThread, tcpip, 0, gCpsSslRandomSeeded, 0x800, gCPS_ThreadPriority);
    OS_CreateThread(&gCpsMaintenanceThread, CPS_RunNetworkMaintenance, 0, gCpsTcpipThreadStack, 0x800, gCPS_ThreadPriority);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& gCpsTcpipThread);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& gCpsMaintenanceThread);
}
