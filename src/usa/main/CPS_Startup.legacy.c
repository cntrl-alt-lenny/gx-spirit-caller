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

extern Random data_0219ee5c;
extern void *(*gCpsAlloc)(u32);
extern Callback gCpsFree;
extern void (*data_0219ee04)(void);
extern int (*data_0219ee34)(void);
extern int data_0219edfc, data_0219ee20, data_0219ee10;
extern unsigned char *data_0219ee44;
/* Ring-buffer size, read offset and write offset: shared between threads and
 * declared as in put_in_buffer, which re-reads them. */
extern volatile unsigned int data_0219ee48, data_0219ee1c, data_0219ee14;
extern unsigned short data_0219ede8, data_0219edf4;
extern unsigned char data_0219ee4c[], data_0219ede4;

typedef struct T T;
extern T data_0219f098, data_0219efd8;
extern int data_021a0620[], data_0219fe20[];
extern int data_02101dc0;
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
        initRandom(&data_0219ee5c, p->seed);
    } else {
        initRandom(&data_0219ee5c, OS_GetTick());
    }
    if (p->alloc && p->free) {
        gCpsAlloc = p->alloc;
        gCpsFree = p->free;
    } else {
        gCpsAlloc = (void *(*)(u32)) empty_func;
        gCpsFree = empty_func;
    }
    data_0219edfc = p->mode;
    if (p->limit) {
        data_0219ede8 = p->limit;
    } else {
        data_0219ede8 = 0x5b4;
    }
    data_0219ee20 = p->c;
    data_0219ee10 = p->d;
    if (p->notify) {
        data_0219ee04 = p->notify;
    } else {
        data_0219ee04 = empty_func;
    }
    if (p->check) {
        data_0219ee34 = p->check;
    } else {
        data_0219ee34 = default_link_is_on;
    }
    data_0219ee44 = p->buffer;
    data_0219ee48 = p->size;
    data_0219ee1c = 0;
    data_0219ee14 = 0;
    data_0219ee5c.seed = data_0219ee5c.multiplier * data_0219ee5c.seed + data_0219ee5c.increment;
    data_0219edf4 = (u32)(((data_0219ee5c.seed >> 32) * 0xf88) >> 32) + 0x400;
    func_02093a20(data_0219ee4c);
    data_0219ede4 = 0;
    OS_CreateThread(&data_0219f098, (int)tcpip, 0, data_021a0620, 0x800, data_02101dc0);
    OS_CreateThread(&data_0219efd8, (int)CPS_RunNetworkMaintenance, 0, data_0219fe20, 0x800, data_02101dc0);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& data_0219f098);
    OS_WakeupThreadDirect((ctx_020919d8_t *)& data_0219efd8);
}
