#include "../game/ov002_duel.h"

struct Bits { unsigned short side:1; unsigned short slot:5; unsigned short rest:10; };
struct Self { unsigned short x; struct Bits bits; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_CanActivateEffect(void *effect, void *context);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_RequestCoinToss(int player,int slot,int count,int prediction);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
int Ov002_ResolveFiendComedian(struct Self *self, void *q) {
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if(Ov002_CanActivateEffect(self,q)==0) return 0;
        if(data_ov002_022cd664[self->bits.side]==1)
            data_ov002_022cf08c.dialogResult=Ov002_Random(2);
        else Ov002_AskForCoinChoice(0x38);
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(self->bits.side,self->bits.slot,1,data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        func_ov002_021e2a4c();
        return 0x7d;
    case 0x7d:
        if(data_ov002_022cf08c.replyValues[1]!=0) {
            int side=1-self->bits.side;
            int count=data_ov002_022cf08c.players[side&1].graveCount;
            if(count!=0) {
                Ov002_QueueRemoveFromPlayByGraveCopy(side,&data_ov002_022cf08c.players[side&1].grave[count-1],1);
                return 0x7d;
            }
        } else {
            int side=self->bits.side;
            int other=(1-side)&1;
            Ov002_SendDeckTopToGrave(side, data_ov002_022cf08c.players[other].graveCount, 0);
        }
        return 0x7c;
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
