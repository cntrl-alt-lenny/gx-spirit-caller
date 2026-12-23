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
extern void func_0208b008(int, int, int);
extern void func_0208c7c8(unsigned int);
extern int func_0208deac(void);
extern int func_0208dfb8(void);
extern void func_02094410(int, int, unsigned int);
extern int OS_SPrintf(char *, const char *, ...);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern char data_ov002_022cbe74[];
extern char data_ov002_022d0ef4[];
extern char data_ov002_022d0f04[];
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } data_02104e6c;
void func_ov002_022a4b80(int *p) {
    char buf[32];
    Obj o;
    struct Mtx22 m;

    int mode, x, y;
    func_0208c7c8(5);
    *(volatile u16 *)0x0400100c &= ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5e10;
    func_02094410(0, func_0208dfb8(), 0x800);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    func_02094410(0, func_0208deac(), 0x800);
    OS_SPrintf(buf, data_ov002_022cbe74, p[1]);
    func_0201d428(&o);
    o.task = func_02006bf0(buf, 4, 0);
    o.bg = 7;
    o.f8 = 0;
    o.fc = 0;
    o.enable = 1;
    o.bank = 7;
    o.f10 = 0x200;
    func_0201e564(&o);
    Task_Invoke(o.task);
    OS_SPrintf(buf, data_ov002_022cbe74, 1-p[1]);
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
    mode = (int)data_02104e6c.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    func_0208b008((u32)&m, 0x1000, 0x1000);
    G2x_SetBGyAffine_((u32)data_ov002_022d0ef4, &m, 128, 16, -x, -y);
    {
    func_0208b008((int)&m, 0x2000, 0x2000);
    G2x_SetBGyAffine_((u32)data_ov002_022d0f04, &m, 128, 16, -x, -y);
    }
    func_020371b8(0x89, -1, 0, 1);
}





