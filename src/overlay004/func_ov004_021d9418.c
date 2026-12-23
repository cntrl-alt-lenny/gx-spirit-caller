typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 a,b; char pad8[0x14]; u32 low8:8; u32 :24; char pad20[4]; u32 :17; u32 mid4:4; u32 :11; char tail[12]; } state_t;
typedef struct { u32 f0,f4,f8,fc; u16 f10,f12; u16 f14:4, flag:1, rest:11; u16 f16; u32 px:7,py:7,mode:3,rest18:15; u32 a:8; u32 b:8; u32 :16; u32 f20,f24; } Obj;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
#define DB_DISPCNT (*(volatile u32 *)0x04001000)
static inline void layers(u32 mask, int on) {
    u32 bits = (DB_DISPCNT & 0x1f00) >> 8;
    if (on) DB_DISPCNT = (DB_DISPCNT & ~0x1f00) | ((bits | mask) << 8);
    else DB_DISPCNT = (DB_DISPCNT & ~0x1f00) | ((bits & ~mask) << 8);
}
typedef struct {
    char pad[0x54];
    int step;
    char pad58[0x2c];
    int index;
    char pad88[0x198];
    int f220, f224, f228, f22c, f230, f234, f238;
} Counters;
extern Counters data_ov004_0220b500;
typedef struct { int scale, mode, unused[2]; void *entry; char pad14[0x84]; } Record;
extern Record data_ov004_02211490;
extern char data_ov004_0220a18c[], data_ov004_0220a1a4[], data_ov004_022915e8[];
extern state_t data_02102c90;
extern void func_02001bc8(u16 *, u16, u16);
extern void func_02001d0c(state_t *, int, int);
extern void func_02001e94(Dims02001e94 *, u16 *, int, int);
extern void func_02004f58(state_t *, const char *, void *, int, int, int);
extern int func_020054a4(const char *, int);
extern void *func_02006c0c(void *, int, int);
extern void Task_Invoke(void *);
extern int func_0201d47c(Obj *);
extern void func_0201e5b8(Obj *);
extern const char *func_0202c0c0(int);
extern void *func_0208dd9c(void);
extern int func_0208de4c(void);
extern int func_0208e0a0(void);
extern void func_02094504(int, void *, int);
extern void func_02094550(int *, int *, u32);
extern void func_ov004_021c9ef0(int);
extern void func_ov004_021c9fcc(void *, int, int, int, int);
extern void func_ov004_021cded0(int);
extern int func_ov004_021d8648(char *);
extern void func_ov004_021d8798(void *, const char *, int);
void func_ov004_021d9418(void) {
    u16 pal[16];
    Obj obj;
    void *task;
    char *vram;
    int i;
    Counters *menu = &data_ov004_0220b500;
    Record *rec = &data_ov004_02211490;
    func_ov004_021cded0(0);
    layers(15, 0);
    func_02001bc8(pal, 0x3860, 0x779b);
    func_02094550((int *)pal, (int *)0x05000400, 32);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 1;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x408;
    func_02094504(0, (void *)func_0208de4c(), 32);
    func_02094504(0, (void *)func_0208e0a0(), 0x800);
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x684;
    func_02094504(0, func_0208dd9c(), 64);
    task = func_02006c0c(data_ov004_0220a18c, 4, 0);
    func_0201d47c(&obj);
    obj.f0 = (u32)task;
    obj.f14 = 8;
    obj.fc = 64;
    obj.f8 = 0;
    obj.mode = 3;
    obj.flag = 1;
    obj.f10 = 0;
    func_0201e5b8(&obj);
    Task_Invoke(task);
    layers(12, 1);
    func_ov004_021c9fcc(rec, (int)data_ov004_0220a1a4, 2, 0xc00, 1);
    func_ov004_021d8648(data_ov004_022915e8);
    func_02001d0c(&data_02102c90, 20, 12);
    vram = (char *)func_0208de4c() + 0x1e20;
    func_02094504(0, vram, 0x1e00);
    for (i = 0; i < 2; i++) {
        const char *text = func_0202c0c0(i + 226);
        int x = (160 - func_020054a4(text, 12)) / 2;
        if (x <= 0) x = 0;
        func_02004f58(&data_02102c90, text, vram, x + 1, 29 + 26 * i, 12);
    }
    func_02001e94((Dims02001e94 *)&data_02102c90, (u16 *)(func_0208e0a0() + 0x20c), 241, 0);
    menu->f238 = 0;
    menu->f230 = 0;
    menu->f22c = 0;
    menu->f228 = 0;
    menu->f224 = 0;
    menu->f234 = 0;
    menu->index = -1;
    if (menu->f220) {
        func_ov004_021cded0(1);
        func_ov004_021c9ef0(225);
        menu->step = 5;
    } else {
        func_ov004_021c9ef0(233);
        menu->step = 4;
        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(223), 0);
    }
}
