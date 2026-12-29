#include "../game/cps_addresses.h"
#include "../game/socket_config.h"
#include "../game/cps_receive.h"
#include "../game/cps_threads.h"
#include "../game/socket_callbacks.h"

#include <nitro/os_time.h>

typedef void (*Callback)(void *);

typedef struct {
    u64 seed, multiplier, increment;
} Random;

extern Random gCpsRandom;
extern void *(*gCpsAlloc)(unsigned int);
extern int (*gCpsLinkIsOnFunc)(void);
extern int gCpsStartMode, gCpsPollSleepTime;
extern unsigned short gCpsMss, gCpsLastLocalPort;
extern unsigned char gOwnMacAddress[], gCpsIpConflict;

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
extern void OS_WakeupThreadDirect(void *thread);

static inline void initRandom(Random *r, u64 seed) {
    r->seed = seed;
    r->multiplier = 0x5d588b656c078965ULL;
    r->increment = 0x269ec3;
}

static inline unsigned int randomBelow(Random *r, unsigned int max) {
    r->seed = r->multiplier * r->seed + r->increment;
    return (unsigned int)(((r->seed >> 32) * max) >> 32);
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
        gCpsAlloc = (void *(*)(unsigned int)) empty_func;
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
    gCpsLastLocalPort = (unsigned int)(((gCpsRandom.seed >> 32) * 0xf88) >> 32) + 0x400;
    OS_GetMacAddress(gOwnMacAddress);
    gCpsIpConflict = 0;
    OS_CreateThread(&gCpsTcpipThread, tcpip, 0, CPS_TCPIP_STACK_TOP,
                    sizeof(gCpsTcpipThreadStack), gCPS_ThreadPriority);
    OS_CreateThread(&gCpsMaintenanceThread, CPS_RunNetworkMaintenance, 0,
                    CPS_MAINTENANCE_STACK_TOP, 0x800, gCPS_ThreadPriority);
    OS_WakeupThreadDirect(&gCpsTcpipThread);
    OS_WakeupThreadDirect(&gCpsMaintenanceThread);
}
