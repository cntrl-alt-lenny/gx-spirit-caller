#include "../game/ov002_duel.h"

typedef struct S { int pad0[2]; int f8, fc, f10; int pad14[8]; int f34; } S;
struct Packed { u32 amount:16, side:1, slot:4, flag:1, other:4, unused:6; };
typedef union { struct Packed b; u32 packed; } Packed;
struct Pending { u32 amount; int side, slot, flag, other; };
struct Card { u32 lo:13, hi:19; };
struct Globals { int f0, f4, f8; char p0[8]; int f14; int f18, f1c, f20; char p1[0x78]; struct Pending pending[2]; struct Card c4; char p2[0x10]; struct Card d8; };
struct Request { u16 card; u16 side:1, rest:15; int fields[5]; };
extern struct Globals gOv002_Battle;
extern S gOv002_BattleSides[];
extern struct Pending gOv002_BattleDamage[];

extern int Ov002_GetSlotEffectValue(int,int,int);
extern int func_ov002_021bacd0(S *);
extern void Ov002_QueueRemoveSlotEffect(int,int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern int Ov002_QueueDestroyCardInBattleBuffer(struct Request *, int);
extern int Ov002_QueueLoseLifePointsByEffect(int,int,int,int);
extern void Ov002_ApplyBattleDamage(struct Pending *);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_021e2fc4(int,int,int);
extern void func_ov002_02244efc(int,u32);
int Ov002_ResolveBattleDamage(int side) {
    S *p = &gOv002_BattleSides[side];
    int other = gOv002_Battle.f4;
    S *q = &gOv002_BattleSides[1-side];
    int i;
    switch(data_ov002_022cf08c.battleStepState) {
    case 0:
        if(gOv002_Battle.f14 == 0) {
            Packed event;
            struct Globals *pending;
            func_ov002_021e2a4c();
            pending = &gOv002_Battle;
            for(i=0; i<2; i++,pending = (struct Globals *)((char *)pending + 0x14)) {
                u32 amount = pending->pending[0].amount;
                if(amount != 0) {
                    if(amount > 0xffff) amount = 0xffff;
                    event.b.amount = amount;
                    event.b.side = pending->pending[0].side;
                    event.b.slot = pending->pending[0].slot;
                    event.b.flag = pending->pending[0].flag;
                    event.b.other = pending->pending[0].other;
                    func_ov002_02244efc(14,event.packed);
                }
            }
            func_ov002_021e2b6c();
        }
        data_ov002_022cf08c.battleStepState++;
        return 0;
    case 1:
        data_ov002_022cf08c.battleStepState++;
        return 0;
    case 2:
        func_ov002_021e2a4c();
        switch(p->f10) {
        case 0x12ac:
            if(func_ov002_021bacd0(p)) Ov002_QueueRemoveSlotEffect(side,gOv002_Battle.f1c,0x12ac,1);
            break;
        case 0x13cb:
            if(gOv002_Battle.f8 == 0 && data_ov002_022cf08c.turnPlayer == side && data_ov002_022cf08c.phase == 3 && q->pad14[6] == 0)
                func_ov002_021e2fc4(((u32)side << 31 & 0x80000000) | 0x1e200000 | (((u32)gOv002_Battle.f1c << 16) & 0x1f0000) | (u16)p->f10,(u16)p->fc,0);
            break;
        }
        if(q->pad14[6] != 0 && side != other && gOv002_Battle.d8.lo != 0) {
            switch(p->f10) {
            case 0x13b1: case 0x16cb: case 0x17e3: case 0x1826: case 0x1861: case 0x19d3: case 0x19d4: case 0x1a93:
                func_ov002_021e2fc4(((u32)side << 31 & 0x80000000) | 0x1e200000 | (((u32)gOv002_Battle.f1c << 16) & 0x1f0000) | (u16)p->f10,(u16)p->fc,0);
                break;
            }
        }
        if(p->pad14[6] != 0 && side != other && gOv002_Battle.c4.lo != 0 && q->f10 == 0x13b1)
            func_ov002_021e2fc4(((u32)other << 31 & 0x80000000) | 0x1e200000 | (((u32)gOv002_Battle.f20 << 16) & 0x1f0000) | (u16)q->f10,(u16)q->fc,0);
        for(i=0; i<2; i++) Ov002_ApplyBattleDamage(&gOv002_BattleDamage[i]);
        for(i=0; i<2; i++) {
            int who = data_ov002_022cf08c.turnPlayer ^ i;
            int n = Ov002_GetSlotEffectValue(who,11,0x1589);
            if(n > 0) Ov002_QueueLoseLifePointsByEffect(1-who,n,1,0x1589);
        }
        if(gOv002_Battle.f8 == 0 && func_ov002_021bacd0(q)) {
            switch(q->f10) {
            case 0x16bf:
                if(q->f8 != 0) {
                    if(q->pad14[6] != 0) {
                        struct Request req = {0};
                        req.side = (u16)other;
                        Ov002_QueueDestroyCardInBattleBuffer(&req,1);
                    } else Ov002_DestroySlotByCardId(other,gOv002_Battle.f20,0,0);
                }
                break;
            case 0x129a:
                if(q->f8 == 0 && side != other) {
                    if(q->pad14[6] != 0) {
                        struct Request req = {0};
                        req.card = q->f10;
                        req.side = (u16)other;
                        Ov002_QueueDestroyCardInBattleBuffer(&req,1);
                    } else Ov002_DestroySlotByCardId(other,gOv002_Battle.f20,0,0);
                }
                break;
            }
        }
        func_ov002_021e2b6c();
        data_ov002_022cf08c.battleStepState++;
        return 0;
    }
    return 1;
}
