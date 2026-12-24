#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0:1; u16 pad:15; u16 unused[2]; u16 index; u16 count; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int a,int b,int c,int d);
extern u32 *func_ov002_021aff6c(int id);
extern int Ov002_CountActiveCardsOf(int a,int b,int c);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_021ee3d8(struct Ov002Self *self,int player,int idx);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern u32 func_ov002_02257668(void *ctx,int (*cb)(void *,int,int));
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveDestinyHeroDreadmaster(struct Ov002Self *p) {
    int n;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_DestroySlots((int)p,func_ov002_02257668(p,(void *)func_ov002_021ee3d8));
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
        Ov002_OpenCardList(p->b0,n+0x27,p->f0,0);
        return 0x7d;
    case 0x7d:
        p->index=0;
        p->count=data_ov002_022cf08c.dialogResult;
        func_ov002_021e2a4c();
        return 0x7c;
    case 0x7c:
        if(p->index<p->count) {
            u32 *v=func_ov002_021aff6c(p->index+1);
            func_ov002_0227acc8(p->b0,v,1,p->f0<<16);
            p->index++;
            return 0x7c;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
