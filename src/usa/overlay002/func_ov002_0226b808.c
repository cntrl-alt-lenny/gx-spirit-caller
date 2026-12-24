#include "../game/ov002_duel.h"

extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int side, Ov002CardWord *slot, int flag);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int func_ov002_0226b808(int side, int flag, int count) {
    int index;
    Ov002CardWord *slot;
    int mode = count == 0;
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        if (data_ov002_022cf08c.players[side & 1].handCount == 0) return 1;
        data_ov002_022cf08c.replyValues[1] = count + mode;
        if (!mode) func_ov002_021e2a4c();
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cf08c.replyValues[1] && data_ov002_022cf08c.players[side & 1].handCount) {
            index = Ov002_Random(data_ov002_022cf08c.players[side & 1].handCount);
            Ov002_QueueCommand((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &data_ov002_022cf08c.players[side & 1].hand[index];
            Ov002_QueueShowTargetCopy(side, 0xb, slot->index * 2 + slot->player);
            if (mode) {
                data_ov002_022cf08c.replyValues[0] = index;
                data_ov002_022cf08c.requestState++;
                return 0;
            }
            Ov002_QueueRemoveFromPlayByHandCopy(side, slot, flag != 0);
            data_ov002_022cf08c.replyValues[0] = slot->index * 2 + slot->player;
            data_ov002_022cf08c.replyValues[1]--;
            return 0;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        if (!mode) func_ov002_021e2b6c();
        return 1;
    }
    return 1;
}
