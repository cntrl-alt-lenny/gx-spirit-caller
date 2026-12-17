typedef unsigned int u32;
typedef unsigned short u16;
typedef struct S { int f0,f4,f8,fc,f10; int pad14[6]; int f2c,f30,f34; } S;
struct G { int f0,f4,f8,fc,f10,f14,f18,f1c,f20,f24; };
struct State { char pad[0xd30]; int step; };
struct Bits { u32 id:9,side:1,slot:4,flag:1,face:1,a:1,b:1,rest:14; };
typedef union { struct Bits b; u32 raw; } Extra;
extern S data_ov002_022cd420[];
extern struct G data_ov002_022cd3f4;
extern struct State data_ov002_022d016c;
extern int func_0202f9e8(int);
extern int func_ov002_021badb0(S *);
/* This caller supplies only two arguments to the four-argument thunk. */
extern int func_ov002_021c8940();
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern int func_ov002_021d59cc(int,int,int,int,u16);
extern void func_ov002_021df62c(int,int,int);
extern int func_ov002_021e30b4(int,int,int);
extern int func_ov002_021fd81c(u32,u16,int);
extern int func_ov002_02254a84(void);
extern int func_ov002_022561e0(void);
static inline u32 pack(u32 player, u32 slot, int card) {
    return ((player << 31) & 0x80000000) | 0x2a200000 | ((slot << 16) & 0x1f0000) | (u16)card;
}
int func_ov002_0225e870(int side) {
    S *p = &data_ov002_022cd420[side];
    int other = data_ov002_022cd3f4.f4;
    S *q = &data_ov002_022cd420[1-side];
    u32 packed;
    int flag;
    Extra extra;
    if (data_ov002_022cd3f4.f8 != 0) return 1;
    switch (data_ov002_022d016c.step) {
    case 0:
        if (func_ov002_02254a84() != 0) return 0;
        if (func_ov002_022561e0() != 0) return 0;
        packed = pack(other, data_ov002_022cd3f4.f20, q->f10);
        if (q->f10 == 0x1770 && data_ov002_022cd3f4.f24 != 0)
            func_ov002_021e30b4(packed,(u16)q->fc,0);
        data_ov002_022d016c.step++;
        return 0;
    case 1:
        packed = pack(side, data_ov002_022cd3f4.f1c, p->f10);
        flag = 0;
        switch (p->f10) {
        case 0x10a6: flag=1; break;
        case 0x112f: case 0x1135:
            if (func_ov002_021badb0(p)) {
                func_ov002_021df62c(side,data_ov002_022cd3f4.f1c,p->fc);
                func_ov002_021d479c((other ? 0x8000:0)|0x47,(u16)data_ov002_022cd3f4.f20,5,0);
            }
            break;
        case 0x15d9: case 0x18e6: flag=q->f2c; break;
        case 0x1657: if(side!=other)flag=1; break;
        case 0x172c: flag=p->f2c!=0 && side!=other; break;
        case 0x1866: flag = !q->f2c; break;
        }
        if (flag) func_ov002_021e30b4(packed,(u16)p->fc,0);
        packed = pack(other, data_ov002_022cd3f4.f20, q->f10);
        flag=0;
        switch(q->f10) {
        case 0x10a6: case 0x1310: case 0x14f1: flag=1; break;
        case 0x1130:
            if(func_ov002_021badb0(q) && func_ov002_021c8940(side,data_ov002_022cd3f4.f1c)!=7) {
                func_ov002_021df62c(other,data_ov002_022cd3f4.f20,q->fc);
                func_ov002_021d479c((side ? 0x8000:0)|0x47,(u16)data_ov002_022cd3f4.f1c,3,0);
            }
            break;
        case 0x1208:
            if(func_ov002_021badb0(q) && func_ov002_021c8940(side,data_ov002_022cd3f4.f1c)!=2) {
                func_ov002_021df62c(other,data_ov002_022cd3f4.f20,q->fc);
                func_ov002_021d59cc(data_ov002_022cd3f4.f0,data_ov002_022cd3f4.f1c,(u16)q->f10,0x21,0);
            }
            break;
        case 0x13b1: flag=p->f2c!=0 && side!=other; break;
        case 0x15d9: case 0x18e6: flag=p->f2c; break;
        case 0x1657: if(side!=other)flag=1; break;
        case 0x172c: flag=q->f2c!=0 && side!=other; break;
        case 0x1866: flag = !p->f2c; break;
        }
        if(flag)func_ov002_021e30b4(packed,(u16)q->fc,0);
        if(data_ov002_022cd3f4.f24 != 0 && func_0202f9e8(data_ov002_022cd3f4.f24) != 0) {
            extra.b.id=q->fc;
            extra.b.side=other;
            extra.b.slot=q->f4;
            extra.b.face=1;
            extra.b.flag=q->f8;
            extra.b.a=0;
            extra.b.b=0;
            if(func_ov002_021fd81c(packed,(u16)extra.b.id,extra.raw)) {
                func_ov002_021d479c((other?0x8000:0)|0x61,(u16)data_ov002_022cd3f4.f24,1,0);
                func_ov002_021e30b4(packed,(u16)q->fc,extra.raw);
            }
        }
        return 1;
    }
    return 1;
}
