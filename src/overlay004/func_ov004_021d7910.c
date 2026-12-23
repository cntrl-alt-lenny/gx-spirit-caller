#include "game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

typedef struct {
    int resource;
    int unk4;
    int offset;
    int dest;
    u16 size;
    u16 unk12;
    u16 flags;
    u16 unk16;
    u32 settings;
    u32 dimensions;
    int tail[2];
} Obj;
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern int func_02006c0c(void *, int, int);
extern void Task_Invoke(void *p);
extern int func_0201d760(int arg);
extern void func_02001bc8(unsigned short *out, unsigned short c1, unsigned short c2);
extern void func_ov004_021c9fcc(void *rec, int a, int b, int c, int d);
extern char *func_0202c0c0(int id);
extern void func_ov004_021d6f20(int, char *, int);
extern int func_ov004_021d7854(void);
extern void func_ov004_021c9ef0(int selfv);
extern char data_ov004_0220a0c0[], data_ov004_0220a0dc[], data_ov004_0220a0f0[], data_ov004_0220a104[];
void func_ov004_021d7910(void) {
    Obj o1, o2, o3;
    unsigned short colors[16];
    Ov004Scene *base = &data_ov004_0220b500;
    int resource;
    int i;
    char *v;
    int found;
    unsigned int display;
    base->panelTimer[1] = 0;
    base->panelTimer[0] = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x4684;
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    resource = func_02006c0c(data_ov004_0220a0c0, 4, 0);
    func_0201d47c(&o1);
    o1.resource = resource;
    o1.flags = (o1.flags & ~0xf) | 8;
    o1.dest = 0x40;
    o1.offset = 0;
    o1.flags |= 0x10;
    o1.settings = (o1.settings & ~0x1c000) | 0xc000;
    o1.size = 0x200;
    func_0201e5b8(&o1);
    Task_Invoke((void *)resource);
    resource = func_02006c0c(data_ov004_0220a0dc, 4, 0);
    func_0201d47c(&o2);
    o2.resource = resource;
    o2.dimensions = (o2.dimensions & ~0xff) | 0x40;
    o2.flags = (o2.flags & ~0xf) | 8;
    o2.dest = 0x440;
    o2.settings = (o2.settings & ~0x7f) | 0x20;
    o2.offset = 0;
    o2.flags |= 0x10;
    o2.settings = (o2.settings & ~0x1c000) | 0xc000;
    o2.size = 0x400;
    func_0201e5b8(&o2);
    Task_Invoke((void *)resource);
    display = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((display & ~4 | 8) << 8);
    resource = func_02006c0c(data_ov004_0220a0f0, 4, 0);
    func_0201d47c(&o3);
    o3.resource = resource;
    o3.flags = (o3.flags & ~0xf) | 9;
    o3.dest = 0xc00;
    o3.offset = 0;
    o3.size = 0x20;
    func_0201e5b8(&o3);
    MIi_CpuCopyFast((int *)func_0201d760(resource), (int *)data_ov004_0220b500.palette, 0x20);
    Task_Invoke((void *)resource);
    func_ov004_021c9fcc(&data_ov004_0220b500.sprites, (int)data_ov004_0220a104, 2, 0x3080, 2);
    func_02001bc8(colors, 0x3040, 0x6a71);
    MIi_CpuCopyFast((int *)colors, (int *)0x05000640, 0x20);
    func_02001bc8(colors, 0x7fff, 0x5500);
    MIi_CpuCopyFast((int *)colors, (int *)0x05000660, 0x20);
    for (i = 0; i < 3; i++) {
        v = func_0202c0c0(i + 0x3c4);
        func_ov004_021d6f20(i, v, 0xc0);
        base->choices[i] = 0;
    }
    base->selection = 0;
    if (base->step > 1) base->step = 3;
    found = func_ov004_021d7854();
    base->unk3cc8 = found;
    base->choices[3] = found;
    base->unk3c90 = 0;
    func_ov004_021c9ef0(0);
}
