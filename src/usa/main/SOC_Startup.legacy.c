typedef unsigned int u32;
typedef void **(*AllocFn)(int, void *);
typedef void (*FreeFn)(int, int *, int);
typedef struct Config {
    u32 flag, a, b, c, d, e;
    void **(*alloc)(void *);
    void (*free)(void *);
    u32 size, unused24, unused28, unused2c, x, y;
} Config;

typedef struct Input {
    u32 unused;
    AllocFn alloc;
    FreeFn free;
    u32 flag, a, b, c, d, e, unused24, unused28, x, y;
} Input;

extern Config gSocStartupConfig;
extern AllocFn gSocAlloc;
extern FreeFn gSocFree;
extern int SOCL_Startup(void *param0);
extern void **AllocFunc_SOCL(void *p);
extern void FreeFunc_SOCL(void *p);

int SOC_Startup(Input *p) {
    u32 v;

    gSocStartupConfig.flag = p->flag == 1;
    v = p->a;
    gSocStartupConfig.a = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->b;
    gSocStartupConfig.b = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->c;
    gSocStartupConfig.c = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->d;
    gSocStartupConfig.d = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->e;
    gSocStartupConfig.e = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    gSocStartupConfig.alloc = AllocFunc_SOCL;
    gSocStartupConfig.free = FreeFunc_SOCL;
    gSocAlloc = p->alloc;
    gSocFree = p->free;
    gSocStartupConfig.size = 0x40;
    gSocStartupConfig.x = p->x;
    gSocStartupConfig.y = p->y;
    return SOCL_Startup(&gSocStartupConfig);
}
