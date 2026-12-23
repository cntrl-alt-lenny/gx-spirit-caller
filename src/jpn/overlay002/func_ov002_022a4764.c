typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *task;
    int f4, f8, fc;
    short f10, f12; u16 bg:4, enable:1, unused:11; u16 f16;
    u32 low:14, bank:3, high:15;
    u32 a:8, b:8;
    char pad[8];
} Obj;
struct Mtx22 { int _[4]; };
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void *func_02006bf0(void *, int, int);
extern void Task_Invoke(void *);
extern int func_020371b8(int, int, int, int);
extern void func_0208b008(struct Mtx22 *, int, int);
extern void func_0208c7c8(unsigned int);
extern int func_0208deac(void);
extern void func_02094410(int, int, unsigned int);
extern int OS_SPrintf(char *, const char *, ...);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void func_0208e230(int *, int, int, int, int);
extern char *data_ov002_022cbd1c[];
extern char data_ov002_022cbe5c[];
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } data_02104e6c;
void func_ov002_022a4764(int *p) {
    char buf[32];
    Obj o;
    struct Mtx22 m;
    int mode, x, y;
    func_0208c7c8(5);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    func_02094410(0, func_0208deac(), 0x800);
    OS_SPrintf(buf, data_ov002_022cbe5c, data_ov002_022cbd1c[p[1]]);
    func_0201d428(&o);
    o.task = func_02006bf0(buf, 4, 0);
    o.bg = 8;
    o.f8 = 0;
    o.fc = 0;
    o.enable = 1;
    o.bank = 7;
    o.f10 = 0x200;
    func_0201e564(&o);
    Task_Invoke(o.task);
    if (p[1] == 3) func_020371b8(0x87, -1, 0, 1);
    mode = (int)data_02104e6c.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    func_0208b008(&m, 0xc00, 0xc00);
    G2x_SetBGyAffine_(0x04001030, &m, 128, 16, -x, -y);
    func_0208e230((int *)0x04001050, 8, 63, 0, 16);
    {
        u32 bits = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 8) << 8);
    }
}



















