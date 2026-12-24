#include "../game/ov002_duel.h"

extern unsigned int func_ov002_021afff0(unsigned int x);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021d7a54(int side, Ov002CardWord *slot, int flag);
extern void func_ov002_021d86b4(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_0226b808(int side, int flag, int count) {
    int index;
    Ov002CardWord *slot;
    int mode = count == 0;
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        if (data_ov002_022cf08c.players[side & 1].handCount == 0) return 1;
        data_ov002_022cf08c.replyValues[1] = count + mode;
        if (!mode) func_ov002_021e2a4c((int)&data_ov002_022cf08c.winner);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cf08c.replyValues[1] && data_ov002_022cf08c.players[side & 1].handCount) {
            index = func_ov002_021afff0(data_ov002_022cf08c.players[side & 1].handCount);
            func_ov002_021d46ac((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &data_ov002_022cf08c.players[side & 1].hand[index];
            func_ov002_021d86b4(side, 0xb, slot->index * 2 + slot->player);
            if (mode) {
                data_ov002_022cf08c.replyValues[0] = index;
                data_ov002_022cf08c.requestState++;
                return 0;
            }
            func_ov002_021d7a54(side, slot, flag != 0);
            data_ov002_022cf08c.replyValues[0] = slot->index * 2 + slot->player;
            data_ov002_022cf08c.replyValues[1]--;
            return 0;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        if (!mode) func_ov002_021e2b6c(data_ov002_022cf08c.requestState);
        return 1;
    }
    return 1;
}
