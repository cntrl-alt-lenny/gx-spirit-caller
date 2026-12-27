#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0:1; u16 pad:15; u16 unused[2]; u16 index; u16 count; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_FitsSlotOwnLevelSumOrGroupExclusion(struct Ov002Self *self,int player,int idx);
extern int Ov002_ListCards(int player,int card,int filter);
extern u32 Ov002_GetSlotMaskWhere(void *effect,int (*test)(void *,int,int));
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDestinyHeroDreadmaster(struct Ov002Self *p) {
    int n;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_DestroySlots((int)p,Ov002_GetSlotMaskWhere(p,(void *)Ov002_FitsSlotOwnLevelSumOrGroupExclusion));
        return 0x7f;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(p->b0)==0) return 0;
        if (Ov002_CanSpecialSummon(p->b0)==0) return 0;
        if (Ov002_ListCards(p->b0,p->f0,0)==0) return 0;
        if (Ov002_CountActiveCards(0x159d)==0 || Ov002_CountActiveCardsOf(p->b0,0x158b,-1)!=0) {
            Ov002_AskYesNo(0x2f);
            return 0x7e;
        }
        return 0;
    case 0x7e:
        if (data_ov002_022cf08c.dialogResult==0) return 0;
        n=Ov002_CountFreeMonsterZones(p->b0);
        if(n>=2) n=2;
        if(n>=0x20) n=0x20;
        Ov002_OpenCardList(p->b0,n+LIST_ADJUSTED_BASE,p->f0,0);
        return 0x7d;
    case 0x7d:
        p->index=0;
        p->count=data_ov002_022cf08c.dialogResult;
        func_ov002_021e2a4c();
        return 0x7c;
    case 0x7c:
        if(p->index<p->count) {
            u32 *v=Ov002_GetListCardByOrder(p->index+1);
            func_ov002_0227acc8(p->b0,v,1,p->f0<<16);
            p->index++;
            return 0x7c;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
