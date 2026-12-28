#include <nitro/os_time.h>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct {
    char pad[0x64];
    u32 flag;
} ctx_020919d8_t;

typedef void (*Callback)(void *);
typedef struct {
    int mode;
    void *(*alloc)(u32);
    Callback free;
    void (*notify)(void);
    int (*check)(void);
    u64 seed;
    unsigned char *buffer;
    unsigned int size;
    unsigned int limit;
    int c, d;
} Config;

typedef struct {
    u64 seed, multiplier, increment;
} Random;

extern Random gCpsRandom;
extern void *(*gCpsAlloc)(u32);
extern Callback gCpsFree;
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

void CPS_Startup(Config *p) {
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
    if (p->limit) {
        gCpsMss = p->limit;
    } else {
        gCpsMss = 0x5b4;
    }
    gDhcpRequestedIpAddress = p->c;
    gCpsPollSleepTime = p->d;
    if (p->notify) {
        gCpsNotify = p->notify;
    } else {
        gCpsNotify = empty_func;
    }
    if (p->check) {
        gCpsLinkIsOnFunc = p->check;
    } else {
        gCpsLinkIsOnFunc = default_link_is_on;
    }
    gCPS_ReceiveBuffer = p->buffer;
    gCpsReceiveBufferSize = p->size;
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
