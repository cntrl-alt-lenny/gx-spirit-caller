#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1, rest:15; u16 pad4; u16 pad6; u16 flags; };
struct State { char pad[0x5a8]; int state; int saved; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e0f5c(int a, int b, int unused, int d);
extern void func_ov002_0226ac6c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022152cc(struct Obj *p) {
    int side;
    int mode=0;
    switch(p->id) {
    case 0x12cc: mode=3; side=p->flags & 1; break;
    case 0x187d: mode=2; side=p->side; break;
    case 0x19b7: mode=2; side=p->side; break;
    }
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.saved=data_ov002_022cf08c.players[side & 1].handCount;
        func_ov002_021e0f5c(side,mode,(int)&data_ov002_022ce1a8,data_ov002_022ce1a8.saved);
        return 0x7f;
    case 0x7f: {
        u32 count=data_ov002_022cf08c.players[side & 1].handCount;
        u32 i;
        int hits=0;
        i=0;
        int delta=count-data_ov002_022ce1a8.saved;
        if(i<count) {
            Ov002CardWord *node;
            Ov002Player *player = &data_ov002_022cf08c.players[side & 1];
            node=player->hand;
            do {
                if(func_ov002_021b3ef8(side,11,0x12a1,node->index*2+node->player)!=0) hits++;
                i++; node++;
            } while(i<player->handCount);
        }
        int amount=delta-1;
        if(hits>1) amount-=hits-1;
        if(amount>0) func_ov002_0226ac6c(side,amount,0,0);
        return 0x7e;
    }
    }
    return 0;
}
