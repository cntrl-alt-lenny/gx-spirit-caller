#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { void *resource; u32 unk4, unk8, unkc; u16 unk10, unk12; unsigned short f14:4, flag14:1, rest14:11; u16 f16; unsigned px:7, py:7, mode:3, rest18:15; unsigned a:8,b:8,pad:16; u32 unk20,unk24; } Obj;
typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { int x,y,z; } Vec;
typedef struct { void *p[3]; } Resources;
typedef struct { unsigned active:1,enabled:1,pad:5,x:9,y:9,pad2:7; unsigned a:8,b:8,pad3:16; unsigned index:8, rest8:24; unsigned rest[2]; } State;
typedef struct { char pad[0x60]; Out *out; char pad64[0x240]; unsigned low:21,index:2,high:9; } Global;
extern Global data_ov000_021c758c;
extern Resources data_ov000_021b562c;
extern Vec data_ov000_021b5638;
extern Req data_ov000_021b565c;
extern char data_020b4748[],data_ov000_021c763c[];
extern int data_ov000_021c75c4[],data_ov000_021c75c8[],data_ov000_021c760c[];
extern State data_ov000_021c7718[];
extern u16 data_ov000_021b5628[][2], data_ov000_021b5614[][2];
extern int data_ov000_021b5610[];
extern const u8 data_ov000_021b55de[][2];
extern void Task_InvokeLocked(void *p);
extern void *func_02006c0c(void *,int,int);
extern int func_0201d47c(Obj *o);
extern int func_0201d4b4(int sel);
extern int func_0201e5b8(Obj *o);
extern void func_0201e7e0(void);
extern void func_0201ef90(int *,int *,int *,int,int,int,Req *,int,int,Out *);
extern void func_ov000_021ac478(State *p,unsigned x,unsigned y,unsigned a,unsigned b);
extern void func_ov000_021ac508(int *p,int a1,int a2);
extern void func_ov000_021ac530(void *p,int v);
extern void func_ov000_021b3314(void *,int,int,int,int,int,int,int,int,int);
extern void func_ov000_021b33f8(void *,Vec);
void func_ov000_021ad8dc(int arg) {
    Obj o;
    Resources resources = data_ov000_021b562c;
    Req req;
    int i;
    State *p;
    unsigned int obj;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x700;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & 0x43) | 0x2600;
    MIi_CpuClearFast(0,func_0201d4b4(2),0x800);
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x04000010 = 0;
    func_0201d47c(&o);
    o.resource = func_02006c0c(resources.p[arg],4,0);
    o.f14 = 0;
    o.px = 0;
    o.py = 0;
    o.unk8 = 0;
    o.unkc = 0x20;
    o.unk20 = 0x20;
    o.unk10 = 0x180;
    func_0201e5b8(&o);
    Task_InvokeLocked(o.resource);
    data_ov000_021c758c.index = arg;
    obj = (unsigned int)data_ov000_021c763c;
    func_ov000_021b3314((void *)obj,0x20,2,0x1d400,1,0,0x10,0xe,0xa,5);
    func_ov000_021b33f8((void *)obj,data_ov000_021b5638);
    GX_LoadOBJPltt(data_020b4748,0x1c0,0x20);
    req = data_ov000_021b565c;
    func_0201e7e0();
    func_0201ef90(data_ov000_021c75c4,data_ov000_021c75c8,data_ov000_021c760c,0x1dc00,0x1e0,1,&req,0,0x20,data_ov000_021c758c.out);
    p = data_ov000_021c7718;
    for (i = 0; i < 1u; i++, p++) {
        func_ov000_021ac478(p,data_ov000_021b5614[i][0],data_ov000_021b5614[i][1],data_ov000_021b5628[i][0],data_ov000_021b5628[i][1]);
        func_ov000_021ac530(p,data_ov000_021b5610[i]);
        func_ov000_021ac508((int *)p,data_ov000_021b55de[(u32)i][0],data_ov000_021b55de[(u32)i][1]);
        p->index = (u8)i;
    }
}
