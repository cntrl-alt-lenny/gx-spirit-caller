#include "../game/ov002_duel.h"

struct G { int f0, other, flag; int pad[3]; int active, card, slot; };
struct S { char pad[0xd2c]; int reset, state; char p1[0x10]; int result; char p2[8]; int ready; char p3[0x10]; int cmd; char p4[0xc]; int x,y; };
extern struct G gOv002_Battle;
extern struct S data_ov002_022d008c;
extern int data_ov002_022cd664[];
struct R { char pad[0x1f8]; int flag; char p[8]; int slot; };
extern struct R data_ov002_022cd444;

extern int Ov002_AskYesNo(int);
extern int func_ov002_021b2fcc(int,int,int);
extern int func_ov002_021b34bc(int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_IsCardActiveAt(int,int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_CountFaceUpCards(int);
extern int Ov002_CanAttackMonster(int,int,int,int,int);
extern int Ov002_CountAttackTargets(int,int);
extern int func_ov002_021c023c(int,int);
extern int func_ov002_021c026c(int,int,int);
extern int Ov002_IsUnaffectedBySpell(int,int,int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueRemoveSlotEffect(int,int,int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueShowActiveCardEffects(int,int);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void func_ov002_02259204(int);
extern void func_ov002_0225923c(int);
extern int func_ov002_02259ff8(int);
extern int Ov002_CanDeclineAttackReplay(int,int);
extern void Ov002_CancelAttackSelection(int,int);
extern int Ov002_FilterAttackTarget(int,int,int);
extern int func_ov002_02266270(int);
extern int Ov002_IsLastTurnBattle(void);
extern void func_ov002_0226af44(int,int,int);
extern void func_ov002_0226afa4(int,int);
extern int Ov002_AiChooseAttackTarget(int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
#define G gOv002_Battle
#define S data_ov002_022d008c
int Ov002_ChooseAttackTarget(int a) {
    int other = 1-a;
    int st;
    int n;
    int t;
    G.other=other;
    st=S.state;
    switch(st) {
    case 0:
        if(G.active) {
            if(Ov002_CanDeclineAttackReplay(a,G.card)==0) S.result=1;
            else if(data_ov002_022cd664[a]==1) S.result=Ov002_AiChooseAttackTarget(a,G.card,0,0);
            else Ov002_AskYesNo(0xdf);
            S.state++;
            return 0;
        }
        S.state=st+1;
    case 1:
        if(G.active && S.result==0) { Ov002_CancelAttackSelection(a,G.card); return 0; }
        if(func_ov002_021c023c(a,G.card)!=0) { G.flag=1; S.state=5; return 0; }
        if(Ov002_IsLastTurnBattle()!=0) {
            other=func_ov002_02266270(other);
            Ov002_AddPlayerEffect(a,0x151e,4,0);
            if(other>=0) { G.slot=other; S.state=5; return 0; }
            S.reset=1; S.state=0; return 0;
        }
        if(Ov002_IsUnaffectedBySpell(a,G.card,1)==0 && func_ov002_021b34bc(other,0x1318)>0) {
            Ov002_QueueShowActiveCardEffects(other,0x1318);
            if(func_ov002_021b34bc(other,0x1318)==1) {
                for(n=0;n<5;n++) if(func_ov002_021b2fcc(other,n,0x1318)!=0) break;
                G.slot=n; S.state=5; return 0;
            }
            S.state=3; return 0;
        }
        switch(func_ov002_021c026c(a,G.card,1)) {
        case 2: G.flag=1; S.state=5; return 0;
        case 1:
            if(Ov002_CountAttackTargets(a,G.card)!=0) {
                if(Ov002_CountActiveCardsOf(other,0x139c,-1)!=0) {
                    Ov002_QueueShowActiveCardEffects(other,0x139c);
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
                if(Ov002_CountFaceUpCards(0x1443)!=0) {
                    t=Ov002_IsCardActiveAt(1,10,0x1443);
                    {Ov002CardWord *b = &data_ov002_022cf08c.players[t&1].slots[10].card;
                    Ov002_QueueCardActivation(t,10,b->index*2+b->player);}
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
                if(Ov002_SlotHasEffect(other,11,0x177a)!=0) {
                    func_ov002_0226afa4(other,0x139c); S.state=10; return 0;
                }
            } else { G.flag=1; S.state=5; return 0; }
            if(data_ov002_022cd664[a]==1) S.result=1;
            else Ov002_AskYesNo(0xe1);
            S.state=2; return 0;
        default: S.state=3; return 0;
        }
    case 2:
        if(S.result!=0) { G.flag=1; S.state=5; return 0; }
        S.state=st+1;
    case 3:
        if(Ov002_CountAttackTargets(a,G.card)>=2) {
            if(Ov002_CountActiveCardsOf(other,0x139c,-1)!=0) {
                Ov002_QueueShowActiveCardEffects(other,0x139c);
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
            if(Ov002_CountFaceUpCards(0x1443)!=0) {
                t=Ov002_IsCardActiveAt(1,10,0x1443);
                {Ov002CardWord *b = &data_ov002_022cf08c.players[t&1].slots[10].card;
                Ov002_QueueCardActivation(t,10,b->index*2+b->player);}
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
            if(Ov002_SlotHasEffect(other,11,0x177a)!=0) {
                func_ov002_0226af44(other,0x139c,G.card); S.state=11; return 0;
            }
        }
        if(data_ov002_022cd664[a]==1) {
            if(G.active) t=Ov002_CanDeclineAttackReplay(a,G.card);
            else t=func_ov002_02259ff8(a);
            if(Ov002_AiChooseAttackTarget(a,G.card,1,t==0)!=0) {
                G.flag=data_ov002_022cd444.flag;
                G.slot=data_ov002_022cd444.slot;
                S.state=5; return 0;
            }
            Ov002_CancelAttackSelection(a,G.card); return 0;
        }
        func_ov002_0229acd0(10,0,0,0);
        for(n=0;n<=4;n++) {
            if(Ov002_CanAttackMonster(a,G.card,other,n,1)!=0) {
                func_ov002_0229acd0(7,other,n,0); break;
            }
        }
        if(G.active && Ov002_CanDeclineAttackReplay(a,G.card)==0 && func_ov002_021c026c(a,G.card,1)!=1)
            func_ov002_0225923c((int)Ov002_FilterAttackTarget);
        else func_ov002_02259204((int)Ov002_FilterAttackTarget);
        S.state++; return 0;
    case 4:
        if(S.ready) {
            if(S.cmd==11) { G.slot=S.x+S.y; S.state=st+1; return 0; }
            S.state=st-1;
        } else {
            if(G.active) { S.state=0; return 0; }
            Ov002_CancelAttackSelection(a,G.card);
        }
        return 0;
    case 5:
        Ov002_QueueRemoveSlotEffect(other,11,0x177a,1);
        if(G.flag) {
            Ov002_QueueCommand((u16)((a?0x8000:0)|0x1a),(u16)G.card,1,0);
            G.slot=5;
            t=Ov002_GetSlotCardId(a,G.card);
            if((t==0x1a41 || t==0x1aaf) && func_ov002_021c023c(a,G.card)==0 && func_ov002_021c026c(a,G.card,1)!=0 && func_ov002_021c026c(a,G.card,0)==0)
                Ov002_AddPlayerEffect(a,(u16)Ov002_GetSlotCardId(a,G.card),4,0);
            return 1;
        }
        Ov002_QueueCommand((u16)((a?0x8000:0)|0x19),(u16)G.card,(u16)G.slot,(u16)G.other);
        return 1;
    case 10:
        if(data_ov002_022cf08c.replyValues[0]!=0) { G.flag=1; S.state=5; return 0; }
        func_ov002_0226af44(other,0x139c,G.card); S.state++; return 0;
    case 11:
        G.slot=(data_ov002_022cf08c.replyValues[0]>>8)&0xff;
        S.state=5; return 0;
    }
    return 1;
}
