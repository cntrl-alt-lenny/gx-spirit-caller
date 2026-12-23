#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int func_ov002_021ae510(int x, int y);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_02281c68(int a, int b);
int func_ov002_0226cc78(int a, int b) {
    int mask;
    int i, j;
    if (data_ov002_022cf08c.requestState == 0) {
        mask = -1;
        if (b == 0x161c) {
            mask = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    if (data_ov002_022cf08c.players[i & 1].slots[j].card.id != 0 && data_ov002_022cf08c.players[i & 1].slots[j].active != 0)
                        mask |= 1 << func_ov002_021c8860(i, j);
                }
            }
        }
        if (data_ov002_022cd664[a] == 1)
            data_ov002_022cf08c.dialogResult = func_ov002_02281c68(a, b);
        else
            func_ov002_021ae510(0xf1, mask);
        data_ov002_022cf08c.requestState++;
        return 0;
    }
    data_ov002_022cf08c.replyValues[0] = data_ov002_022cf08c.dialogResult;
    return 1;
}
