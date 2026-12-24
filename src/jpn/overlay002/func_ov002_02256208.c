#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern void Ov002_QueueSetSlotCounterByAddition(int arg0, int arg1, unsigned int arg2);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
void func_ov002_02256208(int player)
{
    int side = 1-player;
    int i = 5;
    Ov002Player *base = &data_ov002_022cf08c.players[side & 1];
    for (; i<10; i++) {
        if (Ov002_IsCardActiveAt(side,i,0x159b)) {
            if (((base->slots[i].flags >> 5) & 1) == 0) {
                if (func_ov002_021e2fc4((((side << 31) & 0x80000000) | 0x200000) | (((unsigned)i << 16) & 0x1f0000) | 0x159b, (unsigned short)(base->slots[i].card.player + base->slots[i].card.index*2), 0)) {
                    Ov002_QueueSetSlotFlag(side,i,5,1);
                    Ov002_QueueSetSlotCounterByAddition(side,i,1);
                }
            } else {
                Ov002_QueueSetSlotCounterByAddition(side,i,1);
            }
        }
    }
}
