#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u32 resource, unk4, unk8, unkc;
    u16 unk10, unk12;
    unsigned short f14:4, flag14:1, rest14:11;
    u16 f16;
    unsigned px:7, py:7, mode:3, rest18:15;
    unsigned a:8, b:8, :16;
    u32 unk20;
    unsigned short xlo:8, xhi:8;
    unsigned short ylo:8, yhi:8;
} Obj;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { unsigned short count; } state_0201ef3c_t;
typedef struct {
    state_0201ef3c_t *p0; int f4; void *tasks[8]; Out out;
    state_0201ef3c_t *p30; char pad34[12]; void *tasks40[10]; Out out68;
    char pad70[0x1ec]; u32 resource; char pad260[12];
    unsigned flags;
} State;
typedef struct { char pad[0x298]; int resource; char pad29c[16]; unsigned f2ac; unsigned f2b0; } Global;
extern State data_ov000_021c74e4;
extern Global data_ov000_021c74ac;
extern char data_ov000_021b6504[], data_ov000_021b6520[], data_020b4654[];
extern Req data_ov000_021b5578, data_ov000_021b5568;
extern void func_ov000_021ab40c(int idx,int val);
extern void func_ov000_021ab818(void);
extern int func_0201d460(int sel);
extern int func_0201d4dc(int sel);
extern int func_02006bf0(void *,int,int);
extern void func_ov000_021ace18(int arg);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void func_0201eee8(state_0201ef3c_t *p,void **tasks1,void **tasks2);
extern void func_0201e78c(void);
extern void func_0201ef3c(int *a0,int *a1,int *a2,int a3,int s0,int s1,Req *r,int s3,int s4,Out *out);
extern void func_ov000_021af304(void);
extern void func_ov000_021ad384(unsigned int v);
int func_ov000_021acfa4(void) {
    Obj o;
    Req req1;
    Req req2;
    State *s=&data_ov000_021c74e4;
    func_ov000_021ab40c(1,12);
    func_ov000_021ab818();
    GXS_SetGraphicsMode(0);
    *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & 0x43)|0x184;
    *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & 0x43)|0x310;
    MIi_CpuClearFast(0,func_0201d460(7),0x800);
    MIi_CpuClearFast(0,func_0201d460(8),0x800);
    data_ov000_021c74ac.resource=func_02006bf0(data_ov000_021b6504,4,0);
    func_ov000_021ace18(1);
    if ((data_ov000_021c74ac.f2ac <<25 >>31)==0) {
        func_0201d428(&o);
        o.resource=func_02006bf0(data_ov000_021b6520,4,0);
        o.f14=7; o.xlo=0; o.ylo=0x20;
        o.px=0; o.py=0;
        o.xhi=0; o.yhi=4;
        o.f16|=0x4000;
        o.unk8=-1; o.unkc=0x2040; o.unk10=0x800;
        o.flag14=1; o.mode=7;
        func_0201e564(&o);
        s->resource=o.resource;
        s->flags|=0x20;
    }
    GX_LoadBGPltt(data_020b4654,0x1a0,0x20);
    GXS_LoadBGPltt(data_020b4654,0,0x20);
    if ((s->flags <<27 >>31)==0) {
        s->flags|=0x10;
        if(s->p0) func_0201eee8(s->p0,s->tasks,(void **)&s->out);
        req1=data_ov000_021b5578;
        func_0201e78c();
        func_0201ef3c((int *)&s->p0,&s->f4,(int *)s->tasks,0x1c000,0x600,2,&req1,1,0x200,&s->out);
        if(s->p30) func_0201eee8(s->p30,s->tasks40,(void **)&s->out68);
        req2=data_ov000_021b5568;
        func_0201e78c();
        func_0201ef3c((int *)&s->p0,&s->f4,(int *)s->tasks40,0x1c400,0x1a0,1,&req2,0,0x20,&s->out68);
    }
    MIi_CpuClearFast(0,func_0201d460(8),0x800);
    MIi_CpuClearFast(0,func_0201d4dc(8),0x20);
    if((data_ov000_021c74ac.f2b0 <<15 >>31)==0) func_ov000_021af304();
    else func_ov000_021ad384(0);
    *(volatile u32 *)0x04001018=0x1c00000;
    *(volatile u32 *)0x0400101c=0x1c00000;
    *(volatile u16 *)0x0400100a=(*(volatile u16 *)0x0400100a & ~3)|2;
    *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & ~3)|1;
    *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & ~3);
    func_ov000_021ab40c(1,4);
    return 1;
}
