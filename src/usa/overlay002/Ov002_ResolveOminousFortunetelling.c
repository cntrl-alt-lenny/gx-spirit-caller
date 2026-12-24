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
extern int Card_IsMonster(int x);
extern int func_ov002_021ae434(int,int,int,int,int,int);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueShowHandCard(int arg0,int arg1);
extern int func_ov002_022574ac(void *arg0,int arg1);
extern void func_ov002_0226ae88(int arg0,int arg1);
extern void func_ov002_0226afe0(int arg0,int arg1,int arg2);
extern int func_ov002_02281a4c(int player,int slot);
int Ov002_ResolveOminousFortunetelling(struct Self *self,int arg1) {
    int result;
    int id;
    Ov002CardWord *entry;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if(func_ov002_022574ac(self,arg1)==0) return 0;
        func_ov002_0226ae88(1-self->side,0);
        return 0x7f;
    case 0x7f:
        data_ov002_022ce1a8.slot=data_ov002_022cf08c.replyValues[0];
        if(data_ov002_022cd664[self->side]==1) {
            data_ov002_022cf08c.dialogResult=func_ov002_02281a4c(1-self->side,data_ov002_022cf08c.replyValues[0]);
        } else {
            func_ov002_021ae434(0x104,0x1b8,0x1b9,0x1ba,0,15);
        }
        return 0x7e;
    case 0x7e:
        self->choice=data_ov002_022cf08c.dialogResult;
        func_ov002_0226afe0(1-self->side,self->id,data_ov002_022cf08c.dialogResult);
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
