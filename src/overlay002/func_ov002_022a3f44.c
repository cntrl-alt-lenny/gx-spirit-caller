#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *task;
    int f4, f8, fc;
    short f10, f12;
    u16 flags;
    u16 f16;
    u32 f18;
    u32 a : 8, b : 8;
    char pad[8];
} Obj;
extern int func_0201174c(void);
extern void *File_Load(void *, int, int);
extern int GraphicsLoad_Init(Obj *);
extern int GraphicsLoad_Run(Obj *);
extern void Task_Invoke(void *);
extern int func_0208cf58(void);
extern int func_0208cf44(void);
extern void func_0208e2f4(u16 *, int, int);
extern int func_ov002_022b809c(void *, int, int);
extern char data_ov002_022cbed8[], data_ov002_022cbef8[];
extern char data_ov002_022cbf18[], data_ov002_022cbf34[];
extern char data_ov002_022d1b7c[];

void func_ov002_022a3f44(void) {
    Obj x, y;
    void *a, *b;
    u32 flags, bank;
    if (func_0201174c()) {
        a = File_Load(data_ov002_022cbed8, 4, 0);
        b = File_Load(data_ov002_022cbef8, 4, 0);
    } else {
        a = File_Load(data_ov002_022cbf18, 4, 0);
        b = File_Load(data_ov002_022cbf34, 4, 0);
    }
    func_0208e2f4((volatile u16 *)0x04000050, 0x33, -16);
    func_0208e2f4((volatile u16 *)0x04001050, 0x33, -16);
    {
        u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits | 1) << 8);
    }
    func_0208cf58();
    func_0208cf44();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    *(volatile u16 *)0x0400000c &= ~3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400000e &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&x);
    flags = x.flags;
    flags = (flags & ~0xf) | 2;
    x.task = a;
    x.f8 = 0;
    x.flags = flags;
    x.fc = 0;
    x.f10 = 0;
    GraphicsLoad_Run(&x);
    GraphicsLoad_Init(&x);
    x.task = b;
    x.flags = (x.flags & ~0xf) | 3;
    x.f8 = 0;
    x.fc = 0;
    x.f10 = -1;
    GraphicsLoad_Run(&x);
    GXS_SetGraphicsMode(5);
    *(volatile u16 *)0x0400100c &= ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5e10;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&y);
    flags = y.flags;
    y.f8 = 0;
    y.fc = 0;
    y.flags = (flags & ~0xf) | 7;
    flags = y.flags;
    bank = y.f18;
    y.f10 = 0x200;
    y.flags = flags | 0x10;
    y.f18 = (bank & ~0x1c000) | 0x1c000;
    y.task = a;
    GraphicsLoad_Run(&y);
    GraphicsLoad_Init(&y);
    y.flags = (y.flags & ~0xf) | 8;
    y.task = b;
    y.f8 = 0;
    y.fc = 0;
    y.flags |= 0x10;
    y.f18 = (y.f18 & ~0x1c000) | 0x1c000;
    y.f10 = 0x200;
    GraphicsLoad_Run(&y);
    Task_Invoke(a);
    Task_Invoke(b);
    func_ov002_022b809c(data_ov002_022d1b7c, 0x1a, 0);
}
