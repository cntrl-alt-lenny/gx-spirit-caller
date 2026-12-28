struct Ov002CardWord;
#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

/* An Ov002Effect: index and count are its first two targets. */
struct Ov002Self { u16 f0; u16 b0:1; u16 pad:15; u16 unused[2]; u16 index; u16 count; };

extern int Ov002_AskYesNo(int text);
extern void Ov002_OpenCardList(int player,int mode,int card,int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_FitsSlotOwnLevelSumOrGroupExclusion(Ov002Effect *effect, int player, int slot);
extern int Ov002_ListCards(int player,int card,int filter);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDestinyHeroDreadmaster(struct Ov002Self *p) {
    int n;
    switch(EFFECTS.resolveResult) {
    case 0x80:
        Ov002_DestroySlots((Ov002Effect *)p, Ov002_GetSlotMaskWhere(p,
                Ov002_FitsSlotOwnLevelSumOrGroupExclusion));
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
        if (gOv002_Duel.dialogResult==0) return 0;
        n=Ov002_CountFreeMonsterZones(p->b0);
        if(n>=2) n=2;
        if(n>=0x20) n=0x20;
        Ov002_OpenCardList(p->b0,n+LIST_ADJUSTED_BASE,p->f0,0);
        return 0x7d;
    case 0x7d:
        p->index=0;
        p->count=gOv002_Duel.dialogResult;
        Ov002_BeginEventGroup();
        return 0x7c;
    case 0x7c:
        if(p->index<p->count) {
            struct Ov002CardWord *v=Ov002_GetListCardByOrder(p->index+1);
            Ov002_StartSpecialSummonAskPosition(p->b0,v,1,p->f0<<16);
            p->index++;
            return 0x7c;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
