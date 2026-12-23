#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct Obj { void *handle; int f4; int f8; int fc; short size; short unused; unsigned short kind; char pad[0x10]; } Obj;
extern void func_02001d48(int arg);
extern void *func_02006bf0(void *, int, int);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void Task_Invoke(void *p);
extern void func_02001ba8(unsigned short *out, unsigned short c1, unsigned short c2);
extern int func_0201d70c(int arg);
extern char *func_0202c06c(int id);
extern void func_ov004_021d9db0(int,char *,int);
extern void func_ov004_021da660(int index);
extern void func_ov004_021c9eec(void *rec,int a,int b,int c,int d);
extern void func_ov000_021abc70(Ov000Curve *p,int start,int base,int type,int a,int b,int c,int hi,int margin);
extern struct { u32 f0; unsigned mode:3; unsigned rest:29; } data_02104e6c;
extern signed char data_ov004_02209f54[],data_ov004_02209f68[],data_ov004_02209f80[],data_ov004_02209f94[],data_ov004_02209fac[],data_ov004_02209fcc[],data_ov004_02209fe0[];
extern int data_ov004_02200ba0[];
extern int data_ov004_02200c68[];

void func_ov004_021da158(void) {
    Ov004Scene *self = &data_ov004_0220b2a0;
    char a[0x28];
    signed char name[32];
    char b[0x28];
    char c[0x28];
    u16 colors[16];
    char d[0x28];
    void *h;
    int i;
    u16 mode;
    int addr, offset;
    func_02001d48(data_02104e6c.mode);
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 3;
    *(volatile u32 *)0x04001018 = 0;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x4408;
    MIi_CpuClearFast(0,(void *)G2S_GetBG2CharPtr(),0x20);
    MIi_CpuClearFast(0,(void *)G2S_GetBG2ScrPtr(),0x1000);
    h=func_02006bf0(data_ov004_02209f54,4,0);
    func_0201d428((Obj *)a);
    addr=(int)data_ov004_0220b2a0.panelTiles;
    offset=0x5040;
    mode=*(u16 *)(a+20);
    *(int *)(a+12)=offset;
    *(void **)(a)=h;
    *(u16 *)(a+20)=(mode & ~0xf)|7;
    *(int *)(a+8)=addr;
    *(u16 *)(a+16)=0x80;
    func_0201e564((Obj *)a);
    Task_Invoke(h);
    for(i=0;i<2;i++) {
        OS_SPrintf(name,data_ov004_02209f68,i!=0?6:2);
        h=func_02006bf0(name,4,0);
        func_0201d428((Obj *)a);
        int size=(i+5)*32;
        mode=*(u16 *)(a+20);
        *(u16 *)(a+16)=size;
        *(void **)(a)=h;
        *(u16 *)(a+20)=(mode & ~0xf)|7;
        *(int *)(a+12)=-1;
        *(int *)(a+8)=-1;
        func_0201e564((Obj *)a);
        Task_Invoke(h);
    }
    h=func_02006bf0(data_ov004_02209f80,4,0);
    func_0201d428((Obj *)a);
    *(void **)(a)=h;
    *(u16 *)(a+20)=(*(u16 *)(a+20) & ~0xf)|7;
    *(int *)(a+12)=0x7040;
    *(int *)(a+8)=(int)self->cardTiles;
    *(u16 *)(a+16)=0x80;
    func_0201e564((Obj *)a);
    Task_Invoke(h);
    *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & ~3)|3;
    *(volatile u32 *)0x0400101c=0;
    *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & 0x43)|0x604;
    MIi_CpuClearFast(0,G2S_GetBG3CharPtr(),0x40);
    h=func_02006bf0(data_ov004_02209f94,4,0);
    func_0201d428((Obj *)b);
    mode=*(u16 *)(b+20);
    *(int *)(b+12)=0x40;
    *(void **)(b)=h;
    *(u16 *)(b+20)=(mode & ~0xf)|8;
    *(int *)(b+8)=0;
    mode=*(u16 *)(b+20);
    *(u16 *)(b+16)=0x100;
    *(u16 *)(b+20)=mode & ~0x10;
    func_0201e564((Obj *)b);
    Task_Invoke(h);
    h=func_02006bf0(data_ov004_02209fac,4,0);
    func_0201d428((Obj *)c);
    *(u16 *)(c+20)=(*(u16 *)(c+20) & ~0xf)|9;
    *(void **)(c)=h;
    mode=*(u16 *)(c+20);
    *(int *)(c+12)=-1;
    *(u16 *)(c+20)=mode | 0x10;
    *(u16 *)(c+16)=0x400;
    func_0201e564((Obj *)c);
    Task_Invoke(h);
    func_02001ba8(colors,0x7fff,0x3128);
    MIi_CpuCopyFast((int *)colors,(int *)0x05000640,0x20);
    func_02001ba8(colors,0x3860,0x779b);
    MIi_CpuCopyFast((int *)colors,(int *)0x05000660,0x20);
    func_ov004_021da660(0);
    { u32 layers=(*(volatile u32 *)0x04001000 & 0x1f00)>>8; *(volatile u32 *)0x04001000=(*(volatile u32 *)0x04001000 & ~0x1f00) | ((layers | 0xc)<<8); }
    for(i=0;i<4;i++) {
        func_ov004_021d9db0(i+6,func_0202c06c(data_ov004_02200c68[i]+0x3b6),0x80);
    }
    h=func_02006bf0(data_ov004_02209fcc,4,0);
    func_0201d428((Obj *)d);
    *(u16 *)(d+20)=(*(u16 *)(d+20) & ~0xf)|9;
    *(int *)(d+12)=0xc00;
    *(void **)(d)=h;
    *(int *)(d+8)=0;
    *(u16 *)(d+16)=0x20;
    func_0201e564((Obj *)d);
    MIi_CpuCopyFast((int *)func_0201d70c((int)h),(int *)self->palette,0x20);
    Task_Invoke(h);
    func_ov004_021c9eec(&self->sprites,(int)data_ov004_02209fe0,2,0x8480,1);
    Fill32(0,self->drawn,sizeof(self->drawn));
    i=0;
    self->step=i;
    offset=i-1;
    self->selection=offset;
    self->unka8=offset;
    self->unkac=offset;
    self->action=offset;
    self->selectedRow=offset;
    self->unk98=2;
    self->unka0=i;
    self->unk3c90=i;
    self->choices[0]=i;
    func_ov000_021abc70(&self->scrollBar,0xe4,0x22,0x1a,0x9d,0x14,0x14,self->unk98*6,0x14);
}
