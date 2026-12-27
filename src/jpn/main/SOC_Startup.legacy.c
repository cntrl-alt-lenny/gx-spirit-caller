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

extern Config data_0219eca4;
extern AllocFn data_0219ec78;
extern FreeFn data_0219ec74;
extern int SOCL_Startup(void *param0);
extern void **AllocFunc_SOCL(void *p);
extern void FreeFunc_SOCL(void *p);

int SOC_Startup(Input *p) {
    u32 v;

    data_0219eca4.flag = p->flag == 1;
    v = p->a;
    data_0219eca4.a = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->b;
    data_0219eca4.b = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->c;
    data_0219eca4.c = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->d;
    data_0219eca4.d = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    v = p->e;
    data_0219eca4.e = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v <<
        24) & 0xff000000);
    data_0219eca4.alloc = AllocFunc_SOCL;
    data_0219eca4.free = FreeFunc_SOCL;
    data_0219ec78 = p->alloc;
    data_0219ec74 = p->free;
    data_0219eca4.size = 0x40;
    data_0219eca4.x = p->x;
    data_0219eca4.y = p->y;
    return SOCL_Startup(&data_0219eca4);
}
