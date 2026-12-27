#include "game/ov002_choice_ids.h"
#include "game/ov002_duel.h"

struct node; struct Node; struct S021ff3bc; struct Ov002Self;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int phase; int saved; };
struct Row { unsigned id:13; unsigned side:1; unsigned rest:18; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect,int player,int slot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_CanDestroyOtherFaceUpSpellTrap(int card,int side,int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S021ff3bc *effect,int);
extern int func_ov002_021ca3f0(int,int);
extern int Ov002_GetEffectOptionMessage(int id,int index);
extern int Ov002_AskFromFourOptions(int text,int first,int second,int third,int fourth,int flags);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
extern int func_ov002_021d5a08(struct Ov002Self *,int,int,u16,u16,u16);
extern void Ov002_ShowPrompt(int player,int text);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(int,int,int);
extern int Ov002_FindFreeMonsterZone(int);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int func_ov002_02237f58(struct Self *p, int q) {
    int pair;
    int x,y;
    int flags;
    int a,b,c;

    pair=Ov002_GetTargetSlot((struct node *)p,0);
    x=(u8)pair;
    y=(u8)((u16)pair>>8);
    switch (data_ov002_022ce288.phase) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)p,0,0)==0) return 0;
        if (Ov002_EffectStillFitsSlot((int)p,x,y)==0) return 0;
        flags=1;
        if(Ov002_CountSlotsWhere(p,Ov002_CanDestroyOtherFaceUpSpellTrap)!=0) flags|=2;
        if(Ov002_CanActivateSpecialSummonWithFreeZone((struct S021ff3bc *)p,q)!=0) {
            if(func_ov002_021ca3f0(p->side,0x19ed)!=0) flags|=4;
        }
        if(data_ov002_022cd744[p->side]==1) {
            if(flags&4) data_ov002_022cf16c.dialogResult=2;
            else if(flags&2) data_ov002_022cf16c.dialogResult=1;
            else data_ov002_022cf16c.dialogResult=0;
        } else {
            a=Ov002_GetEffectOptionMessage(p->id,0);
            b=Ov002_GetEffectOptionMessage(p->id,1);
            c=Ov002_GetEffectOptionMessage(p->id,2);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT,a,b,c,0,flags);
        }
        return 0x7f;
    case 0x7f:
        p->choice=data_ov002_022cf16c.dialogResult+1;
        Ov002_RequestShowSelection(1-p->side,p->id,data_ov002_022cf16c.dialogResult);
        return 0x7e;
    }
    switch(p->choice) {
    case 1:
        func_ov002_021d5a08((struct Ov002Self *)p,x,y,p->id,3,0);
        return 0;
    case 2:
        switch(data_ov002_022ce288.phase) {
        case 0x7e:
            Ov002_ShowPrompt(p->side,0x8e);
            Ov002_StartSlotSelection(p->side,p->id,(int)Ov002_CanDestroyOtherFaceUpSpellTrap);
            return 0x7d;
        case 0x7d:
            if(Ov002_IsTargetPicked()==0) return 0x7e;
            Ov002_DestroySlot((int)p,data_ov002_022cf16c.selectedPlayer,data_ov002_022cf16c.selectedArea+data_ov002_022cf16c.selectedIndex);
            return 0;
        }
        return 0;
    case 3:
        switch(data_ov002_022ce288.phase) {
        case 0x7e: { struct Row row = {0};
            row.id=0x19ed;
            row.side=p->side;
            data_ov002_022ce288.saved=Ov002_FindFreeMonsterZone(p->side);
            func_ov002_0227adb8(p->side,&row,1,(p->id<<16)|1);
            return 0x7d;
        } case 0x7d: Ov002_QueueAddSlotEffect(x,y,(u16)((u8)p->side|((u8)data_ov002_022ce288.saved<<8)),6,0);
        }
        return 0;
    }
    return 0;
}
