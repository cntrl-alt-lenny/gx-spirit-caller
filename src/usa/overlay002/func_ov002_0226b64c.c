#include "../game/ov002_duel.h"

extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_DiscardHandCard(void *arg0, int arg1, int arg2);
extern void Ov002_SendHandCardToGrave(void *a, void *b, void *c);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int func_ov002_0226b64c(void *side, int flag, int count, int mode) {
    int index;
    Ov002CardWord *slot;
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        data_ov002_022cf08c.replyValues[1] = count;
        if (count == 0 || data_ov002_022cf08c.players[(unsigned int)side & 1].handCount == 0) return 1;
        func_ov002_021e2a4c();
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if (data_ov002_022cf08c.replyValues[1] && data_ov002_022cf08c.players[(unsigned int)side & 1].handCount) {
            index = Ov002_Random(data_ov002_022cf08c.players[(unsigned int)side & 1].handCount);
            Ov002_QueueCommand((side ? 0x8000 : 0) | 0x53, 0, 0, 0);
            slot = &data_ov002_022cf08c.players[(unsigned int)side & 1].hand[index];
            Ov002_QueueShowTargetCopy((int)side, 0xb, slot->index * 2 + slot->player);
            if (mode) Ov002_DiscardHandCard(side, index, flag);
            else Ov002_SendHandCardToGrave(side, slot, (void *)(flag != 0));
            data_ov002_022cf08c.replyValues[0] = slot->index * 2 + slot->player;
            data_ov002_022cf08c.replyValues[1]--;
            return 0;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        func_ov002_021e2b6c();
        return 1;
    }
    return 1;
}
