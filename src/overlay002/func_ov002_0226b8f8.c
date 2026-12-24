#include "game/ov002_duel.h"

extern unsigned int func_ov002_021b00d0(unsigned int x);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021d7b44(int side, Ov002CardWord *slot, int flag);
extern void func_ov002_021d87a4(int arg0, int arg1, int arg2);
extern void func_ov002_021e2b3c(int unused0);
extern void func_ov002_021e2c5c(int unused0);
int func_ov002_0226b8f8(int side, int flag, int count) {
    int index;
    Ov002CardWord *slot;
    int mode = count == 0;
    switch (data_ov002_022cf16c.requestState) {
    case 0:
        if (data_ov002_022cf16c.players[side & 1].handCount == 0) return 1;
        data_ov002_022cf16c.replyValues[1] = count + mode;
        if (!mode) func_ov002_021e2b3c((int)&data_ov002_022cf16c.winner);
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cf16c.replyValues[1] && data_ov002_022cf16c.players[side & 1].handCount) {
            index = func_ov002_021b00d0(data_ov002_022cf16c.players[side & 1].handCount);
            func_ov002_021d479c((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &data_ov002_022cf16c.players[side & 1].hand[index];
            func_ov002_021d87a4(side, 0xb, slot->index * 2 + slot->player);
            if (mode) {
                data_ov002_022cf16c.replyValues[0] = index;
                data_ov002_022cf16c.requestState++;
                return 0;
            }
            func_ov002_021d7b44(side, slot, flag != 0);
            data_ov002_022cf16c.replyValues[0] = slot->index * 2 + slot->player;
            data_ov002_022cf16c.replyValues[1]--;
            return 0;
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    case 2:
        if (!mode) func_ov002_021e2c5c(data_ov002_022cf16c.requestState);
        return 1;
    }
    return 1;
}
