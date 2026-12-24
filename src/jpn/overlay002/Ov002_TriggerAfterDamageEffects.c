#include "../game/ov002_duel.h"

typedef struct S { int f0,f4,f8,fc,f10; int pad14[6]; int f2c,f30,f34; } S;
struct G { int f0,f4,f8,fc,f10,f14,f18,f1c,f20,f24; };
struct Bits { u32 id:9,side:1,slot:4,flag:1,face:1,a:1,b:1,rest:14; };
typedef union { struct Bits b; u32 raw; } Extra;
extern S gOv002_BattleSides[];
extern struct G gOv002_Battle;

extern int Card_GetFlipKind(int);
extern int func_ov002_021bacd0(S *);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueCardActivation(int,int,int);
extern int func_ov002_021e2fc4(int,int,int);
extern int func_ov002_021fd72c(u32,u16,int);
extern int func_ov002_0225499c(void);
extern int func_ov002_022560f8(void);
static inline u32 pack(u32 player, u32 slot, int card) {
    return ((player << 31) & 0x80000000) | 0x2a200000 | ((slot << 16) & 0x1f0000) | (u16)card;
}
int Ov002_TriggerAfterDamageEffects(int side) {
    S *p = &gOv002_BattleSides[side];
    int other = gOv002_Battle.f4;
    S *q = &gOv002_BattleSides[1-side];
    u32 packed;
    int flag;
    Extra extra;
    if (gOv002_Battle.f8 != 0) return 1;
    switch (data_ov002_022cf08c.battleStepState) {
    case 0:
        if (func_ov002_0225499c() != 0) return 0;
        if (func_ov002_022560f8() != 0) return 0;
        packed = pack(other, gOv002_Battle.f20, q->f10);
        if (q->f10 == 0x1770 && gOv002_Battle.f24 != 0)
            func_ov002_021e2fc4(packed,(u16)q->fc,0);
        data_ov002_022cf08c.battleStepState++;
        return 0;
    case 1:
        packed = pack(side, gOv002_Battle.f1c, p->f10);
        flag = 0;
        switch (p->f10) {
        case 0x10a6: flag=1; break;
        case 0x112f: case 0x1135:
            if (func_ov002_021bacd0(p)) {
                Ov002_QueueCardActivation(side,gOv002_Battle.f1c,p->fc);
                Ov002_QueueCommand((other ? 0x8000:0)|0x47,(u16)gOv002_Battle.f20,5,0);
            }
            break;
        case 0x15d9: case 0x18e6: flag=q->f2c; break;
        case 0x1657: if(side!=other)flag=1; break;
        case 0x172c: flag=p->f2c!=0 && side!=other; break;
        case 0x1866: flag = !q->f2c; break;
        }
        if (flag) func_ov002_021e2fc4(packed,(u16)p->fc,0);
        packed = pack(other, gOv002_Battle.f20, q->f10);
        flag=0;
        switch(q->f10) {
        case 0x10a6: case 0x1310: case 0x14f1: flag=1; break;
        case 0x1130:
            if(func_ov002_021bacd0(q) && Ov002_GetSlotType(side,gOv002_Battle.f1c)!=7) {
                Ov002_QueueCardActivation(other,gOv002_Battle.f20,q->fc);
                Ov002_QueueCommand((side ? 0x8000:0)|0x47,(u16)gOv002_Battle.f1c,3,0);
            }
            break;
        case 0x1208:
            if(func_ov002_021bacd0(q) && Ov002_GetSlotType(side,gOv002_Battle.f1c)!=2) {
                Ov002_QueueCardActivation(other,gOv002_Battle.f20,q->fc);
                Ov002_QueueAddSlotEffect(gOv002_Battle.f0,gOv002_Battle.f1c,(u16)q->f10,0x21,0);
            }
            break;
        case 0x13b1: flag=p->f2c!=0 && side!=other; break;
        case 0x15d9: case 0x18e6: flag=p->f2c; break;
        case 0x1657: if(side!=other)flag=1; break;
        case 0x172c: flag=q->f2c!=0 && side!=other; break;
        case 0x1866: flag = !p->f2c; break;
        }
        if(flag)func_ov002_021e2fc4(packed,(u16)q->fc,0);
        if(gOv002_Battle.f24 != 0 && Card_GetFlipKind(gOv002_Battle.f24) != 0) {
            extra.b.id=q->fc;
            extra.b.side=other;
            extra.b.slot=q->f4;
            extra.b.face=1;
            extra.b.flag=q->f8;
            extra.b.a=0;
            extra.b.b=0;
            if(func_ov002_021fd72c(packed,(u16)extra.b.id,extra.raw)) {
                Ov002_QueueCommand((other?0x8000:0)|0x61,(u16)gOv002_Battle.f24,1,0);
                func_ov002_021e2fc4(packed,(u16)q->fc,extra.raw);
            }
        }
        return 1;
    }
    return 1;
}
