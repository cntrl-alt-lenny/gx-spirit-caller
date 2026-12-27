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

extern Random data_0219ef3c;
extern void *(*gCpsAlloc)(u32);
extern Callback gCpsFree;
extern void (*data_0219eee4)(void);
extern int (*data_0219ef14)(void);
extern int data_0219eedc, data_0219ef00, data_0219eef0;
extern unsigned char *data_0219ef24;
/* Ring-buffer size, read offset and write offset: shared between threads and
 * declared as in put_in_buffer, which re-reads them. */
extern volatile unsigned int data_0219ef28, data_0219eefc, data_0219eef4;
extern unsigned short data_0219eec8, data_0219eed4;
extern unsigned char data_0219ef2c[], data_0219eec4;

typedef struct T T;
extern T data_0219f178, data_0219f0b8;
extern int data_021a0700[], data_0219ff00[];
extern int data_02101ea0;
extern void func_02000b60(void *unused0);
/* Empty fallback shared by the callback slots, defined without a prototype. */
extern void empty_func();
extern int default_link_is_on(void);
extern void func_02093a20(unsigned char *);
extern void tcpip(void);
extern void CPS_RunNetworkMaintenance(void);
extern void OS_CreateThread(T *thread, int entry, int, int *stackTop, int stackSize, int priority);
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
        initRandom(&data_0219ef3c, p->seed);
    } else {
        initRandom(&data_0219ef3c, OS_GetTick());
    }
    if (p->alloc && p->free) {
        gCpsAlloc = p->alloc;
        gCpsFree = p->free;
    } else {
        gCpsAlloc = (void *(*)(u32)) empty_func;
        gCpsFree = empty_func;
    }
    data_0219eedc = p->mode;
    if (p->limit) {
        data_0219eec8 = p->limit;
    } else {
        data_0219eec8 = 0x5b4;
    }
    data_0219ef00 = p->c;
    data_0219eef0 = p->d;
    if (p->notify) {
        data_0219eee4 = p->notify;
    } else {
        data_0219eee4 = empty_func;
    }
    if (p->check) {
        data_0219ef14 = p->check;
    } else {
        data_0219ef14 = default_link_is_on;
    }
    data_0219ef24 = p->buffer;
    data_0219ef28 = p->size;
    data_0219eefc = 0;
    data_0219eef4 = 0;
    data_0219ef3c.seed = data_0219ef3c.multiplier * data_0219ef3c.seed + data_0219ef3c.increment;
    data_0219eed4 = (u32)(((data_0219ef3c.seed >> 32) * 0xf88) >> 32) + 0x400;
    func_02093a20(data_0219ef2c);
    data_0219eec4 = 0;
    OS_CreateThread(&data_0219f178, (int)tcpip, 0, data_021a0700, 0x800, data_02101ea0);
    OS_CreateThread(&data_0219f0b8, (int)CPS_RunNetworkMaintenance, 0, data_0219ff00, 0x800, data_02101ea0);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& data_0219f178);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& data_0219f0b8);
}
