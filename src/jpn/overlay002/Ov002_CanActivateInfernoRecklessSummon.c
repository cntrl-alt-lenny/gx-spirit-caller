#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0:1;
    u16 pad1:13;
    u16 bit14:1;
    u16 pad15:1;
} S021ff3bc;
typedef struct {
    u32 copy:9, player:1, slot:4, pad:1, active:1, rest:16;
} SummonDetail;
extern char gOv002_Chain[];

extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateInfernoRecklessSummon(Ov002Effect *self, Ov002Effect *arg) {
    unsigned int i, count;
    int n;
    char *p;
    int side, slot, card;
    SummonDetail *detail = (SummonDetail *)&self->value;
    if (Ov002_CountMonstersWithFilters(1-self->player,1,0)==0) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self,arg)==0) return 0;
    n=*(int *)(gOv002_Chain+0x5d4);
    p=gOv002_Chain;
    count=0;
    for(i=0;i<n;i++,p++) {
        if ((unsigned char)p[0x5dc]==8) count++;
    }
    if(count!=1) return 0;
    if(self->event==8) {
        side=detail->player;
        slot=detail->slot;
        card=Ov002_GetSlotCardId(side,slot);
        if(side!=self->player) return 0;
        if(!detail->active) return 0;
        if(gOv002_Duel.players[side&1].slots[slot].active==0) return 0;
        if(detail->copy != gOv002_Duel.players[side&1].slots[slot].card.index*2 + gOv002_Duel.players[side&1].slots[slot].card.player) return 0;
        if(Card_IsToken(card)!=0) return 0;
        if(Ov002_GetSlotAttack(side,slot)>0x5dc) return 0;
        self->targets[1]=card;
        if(gOv002_Duel.players[self->player&1].deckCount==0) {
            int v=Ov002_GetCardListArgument(self);
            if(Ov002_CountListableCards(self->player,self->id,v)==0) return 0;
        }
        return 1;
    }
    return 0;
}
