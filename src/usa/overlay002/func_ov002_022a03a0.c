#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned short u16;
typedef struct {
    void *task;
    int f4;
    int *f8;
    int fc;
    short f10;
    u16 g12;
    u16 f14;
    u16 g16;
    unsigned f18;
    unsigned int a:8, b:8;
    char pad[8];
} Obj;
typedef struct { char pad[4]; int kind; char pad2[0x2c]; int f34; char pad3[0x5c]; int buf0[16], buf1[16], buf2[16]; } Self;
extern char data_ov002_022cbb44[], data_ov002_022cbb60[], data_ov002_022cbb7c[], data_ov002_022cbb94[];
extern void *File_Load(void *buf, int a, int b);
extern int GraphicsLoad_Init(Obj *);
extern int GraphicsLoad_Run(Obj *);
extern void Task_Invoke(void *p);

void func_ov002_022a03a0(Self *o, int n) {
    Obj d;
    int flag = 0;
    int w;
    int k = 0xdc40;
    char *name;
    GraphicsLoad_Init(&d);
    switch (o->kind) {
    case 0x20:
        w = 2;
        o->f34 = 2;
        name = data_ov002_022cbb44;
        break;
    case 0xb:
        o->f34 = 0x16;
        name = data_ov002_022cbb60;
        w = 7;
        flag = 1;
        break;
    default:
        if (o->kind < 0) {
            o->f34 = 0x15;
            name = data_ov002_022cbb7c;
            w = 6;
            k = 0x1040;
            flag = 1;
        } else {
            name = data_ov002_022cbb94;
            w = 3;
        }
    }
    d.task = File_Load(name, 4, 0);
    d.f14 = (d.f14 & ~0xf) | 8;
    d.f8 = flag ? 0 : o->buf0;
    d.fc = k;
    d.f18 = (d.f18 & ~0x1c000) | 0x1c000;
    d.f10 = w << 9;
    d.f14 |= 0x10;
    GraphicsLoad_Run(&d);
    Task_Invoke(d.task);
    if (flag) return;
    if (o->kind == 0x20) {
        MIi_CpuCopyFast(o->buf0, (int *)G2S_GetBG3ScrPtr(), 0x80);
        return;
    }
    {
        int m;
        int i;
        int dest;
        o->f34 = n;
        MIi_CpuCopyFast(o->buf0, (int *)G2S_GetBG3ScrPtr(), 0x40);
        m = n - 2;
        i = 0;
        for (; i < m; i++) {
            dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
            MIi_CpuCopyFast(o->buf1, (int *)dest, 0x40);
        }
        dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
        MIi_CpuCopyFast(o->buf2, (int *)dest, 0x40);
    }
}
