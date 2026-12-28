typedef unsigned int u32;
#include "../game/dwc_session.h"

typedef void *(*AllocFn)(int, int);
typedef void (*FreeFn)(int, void *, int);

typedef struct Config {
    u32 flag, a, b, c, d, e;
    void **(*alloc)(void *);
    void (*free)(void *);
    u32 size, unused24, unused28, unused2c, x, y;
} Config;


extern Config gSocStartupConfig;
extern AllocFn gSocAlloc;
extern FreeFn gSocFree;
extern int SOCL_Startup(void *param0);
extern void **AllocFunc_SOCL(void *p);
extern void FreeFunc_SOCL(void *p);

int SOC_Startup(DwcApSocketSettings *p) {
    u32 v;

    gSocStartupConfig.flag = p->isAutoAddress == 1;
    v = p->address;
    gSocStartupConfig.a = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->subnetMask;
    gSocStartupConfig.b = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->gateway;
    gSocStartupConfig.c = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->dns1;
    gSocStartupConfig.d = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->dns2;
    gSocStartupConfig.e = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    gSocStartupConfig.alloc = AllocFunc_SOCL;
    gSocStartupConfig.free = FreeFunc_SOCL;
    gSocAlloc = p->alloc;
    gSocFree = p->free;
    gSocStartupConfig.size = 0x40;
    gSocStartupConfig.x = p->unk24[2];
    gSocStartupConfig.y = p->unk24[3];
    return SOCL_Startup(&gSocStartupConfig);
}
