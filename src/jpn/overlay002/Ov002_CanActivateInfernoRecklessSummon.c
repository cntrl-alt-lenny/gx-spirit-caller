#include "../game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0:1;
    u16 pad1:13;
    u16 bit14:1;
    u16 pad15:1;
} S021ff3bc;
typedef struct {
    u16 id;
    u16 player:1;
    u16 pad:5;
    u16 kind:6;
    u16 pad2:4;
    u16 unused[3];
    u16 card;
    u32 unused2[2];
    u32 value:9;
    u32 side:1;
    u32 slot:4;
    u32 pad3:1;
    u32 active:1;
    u32 pad4:16;
} Self;
extern char data_ov002_022ce1a8[];

extern int Ov002_CountMonstersWithFilters(int, int, int);
extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);
extern int Ov002_GetSlotCardId(int, int);
extern int Card_IsToken(int unused0);
extern int Ov002_GetSlotAttack(int a, int b);
extern int func_ov002_0223f5dc(Self *);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
int Ov002_CanActivateInfernoRecklessSummon(Self *self, int arg) {
    unsigned int i, count;
    int n;
    char *p;
    int side, slot, card;
    if (Ov002_CountMonstersWithFilters(1-self->player,1,0)==0) return 0;
    if (func_ov002_021ff2cc((S021ff3bc *)self,arg)==0) return 0;
    n=*(int *)(data_ov002_022ce1a8+0x5d4);
    p=data_ov002_022ce1a8;
    count=0;
    for(i=0;i<n;i++,p++) {
        if ((unsigned char)p[0x5dc]==8) count++;
    }
    if(count!=1) return 0;
    if(self->kind==8) {
        side=self->side;
        slot=self->slot;
        card=Ov002_GetSlotCardId(side,slot);
        if(side!=self->player) return 0;
        if(!self->active) return 0;
        if(data_ov002_022cf08c.players[side&1].slots[slot].active==0) return 0;
        if(self->value != data_ov002_022cf08c.players[side&1].slots[slot].card.index*2 + data_ov002_022cf08c.players[side&1].slots[slot].card.player) return 0;
        if(Card_IsToken(card)!=0) return 0;
        if(Ov002_GetSlotAttack(side,slot)>0x5dc) return 0;
        self->card=card;
        if(data_ov002_022cf08c.players[self->player&1].deckCount==0) {
            int v=func_ov002_0223f5dc(self);
            if(Ov002_CountListableCards(self->player,self->id,v)==0) return 0;
        }
        return 1;
    }
    return 0;
}
