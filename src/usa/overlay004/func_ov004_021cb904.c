#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct Obj {
    int resource, unused, dest, offset;
    u16 size;
    u16 pad;
    u16 flags;
    char tail[18];
} Obj;
extern void func_02001ba8(unsigned short *out, unsigned short c1, unsigned short c2);
extern void func_02001d48(int arg);
extern int func_02006bf0(void *, int, int);
extern void Task_Invoke(void *p);
extern int func_0201d428(Obj *o);
extern int func_0201d70c(int arg);
extern int func_0201e564(Obj *o);
extern char *func_0202c06c(int id);
extern void func_ov000_021abc70(Ov000Curve *p, int start, int base, int type, int a, int b, int c, int hi, int margin);
extern void func_ov004_021c9eec(void *rec, int a, int b, int c, int d);
extern void func_ov004_021ca418(void);
extern void func_ov004_021cb55c(int,char *,int);
extern void func_ov004_021cbe80(int index);
extern int func_ov004_021d855c(char *self);
extern struct { u32 first; unsigned int mode:3; unsigned int rest:29; } data_02104e6c;
extern signed char data_ov004_02209974[],data_ov004_02209988[],data_ov004_022099a0[],data_ov004_022099b4[],data_ov004_022099cc[],data_ov004_022099ec[],data_ov004_02209a00[];
extern char data_ov004_02291388[];
static inline void layers(volatile u32 *reg, u32 mask, int on) {
    u32 bits = (*reg & 0x1f00) >> 8;
    if (on) *reg = (*reg & ~0x1f00) | ((bits | mask) << 8);
    else *reg = (*reg & ~0x1f00) | ((bits & ~mask) << 8);
}

void func_ov004_021cb904(void) {
    Obj a;
    signed char name[32];
    Obj b;
    Obj c;
    u16 colors[16];
    Obj d;
    Ov004Scene *self;
    int resource;
    int i;
    layers((volatile u32 *)0x04000000,14,0);
    layers((volatile u32 *)0x04001000,6,0);
    self = &data_ov004_0220b2a0;
    self->unk44 = 0;
    func_ov004_021ca418();
    func_02001d48(data_02104e6c.mode);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 3;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x4410;
    MIi_CpuClearFast(0,G2S_GetBG2CharPtr(),0x20);
    MIi_CpuClearFast(0,G2S_GetBG2ScrPtr(),0x1000);
    resource = func_02006bf0(data_ov004_02209974,4,0);
    func_0201d428(&a);
    a.resource = resource;
    a.flags = (a.flags & ~15) | 7;
    a.offset = 0x5040;
    a.dest = (int)data_ov004_0220b2a0.panelTiles;
    a.size = 0x80;
    func_0201e564(&a);
    Task_Invoke((void *)resource);
    for (i=1;i<4;i++) {
        OS_SPrintf(name,data_ov004_02209988,i+1);
        resource = func_02006bf0(name,4,0);
        func_0201d428(&a);
        a.resource = resource;
        a.flags = (a.flags & ~15) | 7;
        a.size = (i+4)*32;
        a.offset = -1;
        a.dest = -1;
        func_0201e564(&a);
        Task_Invoke((void *)resource);
    }
    resource = func_02006bf0(data_ov004_022099a0,4,0);
    func_0201d428(&a);
    a.resource = resource;
    a.flags = (a.flags & ~15) | 7;
    a.offset = 0x7040;
    a.dest = (int)self->cardTiles;
    a.size = 0x80;
    func_0201e564(&a);
    Task_Invoke((void *)resource);
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    *(volatile u32 *)0x0400101c = 0;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x604;
    MIi_CpuClearFast(0,(int)G2S_GetBG3CharPtr(),0x40);
    resource = func_02006bf0(data_ov004_022099b4,4,0);
    func_0201d428(&b);
    b.resource = resource;
    b.flags = (b.flags & ~15) | 8;
    b.offset = 0x40;
    b.dest = 0;
    b.flags &= ~16;
    b.size = 0x100;
    func_0201e564(&b);
    Task_Invoke((void *)resource);
    resource = func_02006bf0(data_ov004_022099cc,4,0);
    func_0201d428(&c);
    c.resource = resource;
    c.flags = (c.flags & ~15) | 9;
    c.offset = -1;
    c.flags |= 16;
    c.size = 0x400;
    func_0201e564(&c);
    Task_Invoke((void *)resource);
    func_02001ba8(colors,0x7fff,0x3128);
    MIi_CpuCopyFast((int *)colors,(int *)0x05000640,0x20);
    func_02001ba8(colors,0x3860,0x779b);
    MIi_CpuCopyFast((int *)colors,(int *)0x05000660,0x20);
    func_ov004_021cbe80(0);
    for (i=0;i<3;i++) func_ov004_021cb55c(i+6,func_0202c06c(i+0x3b8),0x80);
    resource = func_02006bf0(data_ov004_022099ec,4,0);
    func_0201d428(&d);
    d.flags = (d.flags & ~15) | 9;
    d.offset = 0xc00;
    d.resource = resource;
    d.dest = 0;
    d.size = 0x20;
    func_0201e564(&d);
    MIi_CpuCopyFast((int *)func_0201d70c(resource),(int *)self->palette,0x20);
    Task_Invoke((void *)resource);
    func_ov004_021c9eec(&self->sprites,(int)data_ov004_02209a00,2,0x8080,1);
    func_ov004_021d855c(data_ov004_02291388);
    layers((volatile u32 *)0x04000000,14,1);
    layers((volatile u32 *)0x04001000,12,1);
    GX_DispOn();
    *(volatile u32 *)0x04001000 |= 0x10000;
    Fill32(0,self->drawn,sizeof(self->drawn));
    self->selection=-1;
    self->unka8=-1;
    self->unkac=-1;
    self->action=-1;
    self->unka0=0;
    self->unk98=2;
    func_ov000_021abc70(&self->scrollBar,0xe4,0x22,0x1a,0x9d,0x14,0x14,self->unk98*6,0x14);
    self->unk94=0;
    self->slide=0;
}
