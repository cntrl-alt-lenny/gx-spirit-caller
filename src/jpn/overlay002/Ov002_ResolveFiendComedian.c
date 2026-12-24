#include "../game/ov002_duel.h"

struct Bits { unsigned short side:1; unsigned short slot:5; unsigned short rest:10; };
struct Self { unsigned short x; struct Bits bits; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_CanActivateEffect(void *p, void *q);
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021ae584(int x);
extern void func_ov002_0226b13c(int arg0,int arg1,int arg2,int arg3);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0,void *arg1,int arg2);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
int Ov002_ResolveFiendComedian(struct Self *self, void *q) {
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if(Ov002_CanActivateEffect(self,q)==0) return 0;
        if(data_ov002_022cd664[self->bits.side]==1)
            data_ov002_022cf08c.dialogResult=Ov002_Random(2);
        else func_ov002_021ae584(0x38);
        return 0x7f;
    case 0x7f:
        func_ov002_0226b13c(self->bits.side,self->bits.slot,1,data_ov002_022cf08c.dialogResult);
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
