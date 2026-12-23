#include <nitro/gx_load.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *resource;
    u32 unk4, unk8, unkc;
    u16 unk10, unk12;
    unsigned short mode:4, rest14:12;
    u16 f16;
    unsigned x:7, y:7, rest18:18;
    unsigned a:8, b:8, rest1c:16;
    u32 unk20, unk24;
} Obj;
typedef struct { int f0, f4, f8, fc; } Req;
typedef struct { int f0, f4; } Out;
typedef struct { int x,y,z; } Vec;
typedef struct { void *p[3]; } Table;
typedef struct {
    unsigned active:1, enabled:1, pad:5, x:9, y:9, pad2:7;
    unsigned a:8, b:8, pad3:16;
    unsigned index:8, rest8:24;
    unsigned rest[2];
} State;
typedef struct { u16 x,y; } Pair;
struct Global { char pad[0x60]; Out *out; char pad64[0x240]; unsigned low:21, index:2, high:9; };
extern struct Global data_ov000_021c74ac;
extern char data_ov000_021c755c[];
extern int data_ov000_021c74e4[], data_ov000_021c74e8[], data_ov000_021c752c[];
extern State data_ov000_021c7638[];
extern const Table data_ov000_021b5550;
extern const Vec data_ov000_021b555c;
extern const Req data_ov000_021b5598;
extern const Pair data_ov000_021b5528[], data_ov000_021b5514[];
extern const int data_ov000_021b5500[];
extern const unsigned char data_ov000_021b54f2[][2];
extern char data_020b4654[];
extern void Task_InvokeLocked(void *p);
extern int func_0201d428(Obj *o);
extern int func_0201d460(int sel);
extern void *func_02006bf0(void *p, int a, int b);
extern int func_0201e564(Obj *o);
extern void func_0201e78c(void);
extern void func_0201ef3c(int *, int *, int *, int, int, int, Req *, int, int, Out *);
extern void func_ov000_021b3228(void *,int,int,int,int,int,int,int,int,int);
extern void func_ov000_021b330c(void *,Vec);
extern void func_ov000_021ac398(State *p, unsigned x, unsigned y, unsigned a, unsigned b);
extern void func_ov000_021ac450(void *p, int v);
extern void func_ov000_021ac428(int *p, int a1, int a2);
void func_ov000_021ad580(unsigned arg) {
    Obj o;
    Table table = data_ov000_021b5550;
    Req req;
    int i;
    State *p;
    void *object;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x700;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x600;
    MIi_CpuClearFast(0,func_0201d460(2),0x800);
    *(volatile u32 *)0x04000018 = 0;
    *(volatile u32 *)0x0400001c = 0;
    func_0201d428(&o);
    o.resource=func_02006bf0(table.p[arg],4,0);
    o.mode=3;
    o.x=0;
    o.y=0;
    o.unk8=0;
    o.unkc=0x20;
    o.unk20=0x20;
    o.unk10=0x180;
    func_0201e564(&o);
    Task_InvokeLocked(o.resource);
    data_ov000_021c74ac.index=arg;
    object=data_ov000_021c755c;
    func_ov000_021b3228(object,0x20,2,0x1d400,1,0,0x10,0xe,0xa,5);
    func_ov000_021b330c(object,data_ov000_021b555c);
    GX_LoadOBJPltt(data_020b4654,0x1c0,0x20);
    req=data_ov000_021b5598;
    func_0201e78c();
    func_0201ef3c(data_ov000_021c74e4,data_ov000_021c74e8,data_ov000_021c752c,0x1dc00,0x1e0,1,&req,0,0x20,data_ov000_021c74ac.out);
    p=data_ov000_021c7638;
    for (i=0; (unsigned)i<1; i++, p++) {
        func_ov000_021ac398(p,data_ov000_021b5514[i].x,data_ov000_021b5514[i].y,data_ov000_021b5528[i].x,data_ov000_021b5528[i].y);
        func_ov000_021ac450(p,data_ov000_021b5500[i]);
        func_ov000_021ac428((int *)p, data_ov000_021b54f2[i][0], data_ov000_021b54f2[i][1]);
        p->index=(unsigned char)i;
    }
}
