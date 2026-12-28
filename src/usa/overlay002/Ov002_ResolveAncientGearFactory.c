#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 player:1; u16 rest:15; u16 f4,f6,value,count; };
struct State { char pad[0x5a8]; int phase; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_GetOwnListableHandAction(int a,int b,int c);
extern void Ov002_AiPickTarget(int player,int policy,int (*filter)(int,int,int));
extern void func_ov002_02259204(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetHandCardLevel(int side,int copy);
extern void Ov002_QueueShowHandCard(int player,int copy);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
extern unsigned int Card_GetLevel(int id);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
extern void Ov002_EndEventGroup(void);
struct Ov002Effect;
int Ov002_ResolveAncientGearFactory(struct Self *self, struct Ov002Effect *q) {
    switch(gOv002_Chain.phase) {
    case 128:
        if (!Ov002_CanActivateEffect(self,q)) return 0;
        Ov002_ShowPrompt(self->player,0x49);
        return 127;
    case 127:
        if (gOv002_PlayerTypes[self->player]==1) {
            Ov002_AiPickTarget(self->player,self->f0,Ov002_GetOwnListableHandAction);
        } else {
            func_ov002_02259204(Ov002_GetOwnListableHandAction);
        }
        return 126;
    case 126:
        {
            Ov002CardWord *key;
            if (!Ov002_IsTargetPicked()) return 128;
            key=gOv002_Duel.players[self->player&1].hand;
            key+=gOv002_Duel.selectedIndex;
            self->value=key->index*2+key->player;
            self->count=Ov002_GetHandCardLevel(self->player,self->value)*2;
            Ov002_QueueShowHandCard(self->player,self->value);
            return 125;
        }
    case 125:
        Ov002_ShowPrompt(self->player,MSG_REMOVE_FROM_GRAVE);
        Ov002_BeginEventGroup();
        return 124;
    case 124:
        Ov002_OpenCardList(self->player,LIST_CHOOSE_ONE,self->f0,self->count<<16);
        return 123;
    case 123:
        Ov002_QueueRemoveFromPlayByGraveCopy(self->player,Ov002_GetChosenListCard(),0);
        self->count-=Card_GetLevel(((Ov002CardWord *)Ov002_GetChosenListCard())->id);
        return self->count ? 124 : 122;
    case 122:
        Ov002_AddPlayerEffect(self->player,self->f0,1,self->value);
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
