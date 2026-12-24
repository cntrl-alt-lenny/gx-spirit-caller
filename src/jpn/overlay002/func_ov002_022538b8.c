#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_GetSlotCardId(int a, int b);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
int func_ov002_022538b8(int a) {
    int side, j, i, lo, hi;
    if (Card_IsMonster(a) != 0) { lo=0; hi=4; }
    else { lo=5; hi=9; }
    for(i=0;i<2;i++) {
        side=data_ov002_022cf08c.turnPlayer^i;
        for(j=lo;j<=hi;j++) {
            if (a==Ov002_GetSlotCardId(side,j) && data_ov002_022cf08c.players[side&1].slots[j].active && !(((data_ov002_022cf08c.players[side&1].slots[j].flags>>1)|(data_ov002_022cf08c.players[side&1].slots[j].flags>>2))&1) && data_ov002_022cf08c.players[side&1].slots[j].counter) {
                func_ov002_021e2fc4(((side<<31)&0x80000000)|0x200000|((j<<16)&0x1f0000)|(unsigned short)a,(unsigned short)(data_ov002_022cf08c.players[side&1].slots[j].card.index*2+data_ov002_022cf08c.players[side&1].slots[j].card.player),data_ov002_022cf08c.players[side&1].slots[j].counter);
                Ov002_QueueSetSlotCounter(side,j,0);
                return 1;
            }
        }
    }
    return 0;
}
