#include "../game/ov002_duel.h"

extern unsigned int func_ov002_021afff0(unsigned int x);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
extern void func_ov002_021d7b2c(void *a, void *b, void *c);
extern void func_ov002_021d86b4(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_0226b64c(void *side, int flag, int count, int mode) {
    int index;
    Ov002CardWord *slot;
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        data_ov002_022cf08c.replyValues[1] = count;
        if (count == 0 || data_ov002_022cf08c.players[(unsigned int)side & 1].handCount == 0) return 1;
        func_ov002_021e2a4c(data_ov002_022cf08c.players[(unsigned int)side & 1].handCount);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cf08c.replyValues[1] && data_ov002_022cf08c.players[(unsigned int)side & 1].handCount) {
            index = func_ov002_021afff0(data_ov002_022cf08c.players[(unsigned int)side & 1].handCount);
            func_ov002_021d46ac((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &data_ov002_022cf08c.players[(unsigned int)side & 1].hand[index];
            func_ov002_021d86b4((int)side, 0xb, slot->index * 2 + slot->player);
            if (mode) func_ov002_021d7880(side, index, flag);
            else func_ov002_021d7b2c(side, slot, (void *)(flag != 0));
            data_ov002_022cf08c.replyValues[0] = slot->index * 2 + slot->player;
            data_ov002_022cf08c.replyValues[1]--;
            return 0;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        func_ov002_021e2b6c(data_ov002_022cf08c.requestState);
        return 1;
    }
    return 1;
}
