#include "../game/ov002_duel.h"

typedef struct Card {
    u16 id;
    u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
    u16 unused4:5; u16 active:1; u16 unused5:10;
    u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 choice; };
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_AskFromFourOptions(int text,int first,int second,int third,int fourth,int flags);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueShowHandCard(int player,int copy);
extern int Ov002_RunCanActivateTest(void *effect,int context);
extern void Ov002_RequestRandomHandChoice(int player,int removeCount);
extern void Ov002_RequestShowSelection(int player,int effectId,int selection);
extern int Ov002_AiGuessHandCardKind(int player,int handIndex);
int Ov002_ResolveOminousFortunetelling(struct Self *self,int arg1) {
    int result;
    int id;
    Ov002CardWord *entry;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if(Ov002_RunCanActivateTest(self,arg1)==0) return 0;
        Ov002_RequestRandomHandChoice(1-self->side,0);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.slot=data_ov002_022cf08c.replyValues[0];
        if(data_ov002_022cd664[self->side]==1) {
            data_ov002_022cf08c.dialogResult=Ov002_AiGuessHandCardKind(1-self->side,data_ov002_022cf08c.replyValues[0]);
        } else {
            Ov002_AskFromFourOptions(0x104,0x1b8,0x1b9,0x1ba,0,15);
        }
        return 0x7e;
    case 0x7e:
        self->choice=data_ov002_022cf08c.dialogResult;
        Ov002_RequestShowSelection(1-self->side,self->id,data_ov002_022cf08c.dialogResult);
        return 0x7d;
    case 0x7d:
        entry=&data_ov002_022cf08c.players[(1-self->side)&1].hand[data_ov002_022ce1a8.slot];
        Ov002_QueueShowHandCard(1-self->side,entry->index*2+entry->player);
        id=data_ov002_022cf08c.players[(1-self->side)&1].hand[data_ov002_022ce1a8.slot].id;
        result=0;
        switch(self->choice) {
        case 0: result=Card_IsMonster(id); break;
        case 1: result=Card_GetType(id)==0x16; break;
        case 2: result=Card_GetType(id)==0x17; break;
        }
        if(result) Ov002_DealEffectDamage((Card *)self,1-self->side,0x2bc);
        return 0;
    }
    return 0;
}
