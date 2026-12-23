#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];
extern int func_ov002_021ae5f0(int x, int y);
extern int func_ov002_021c8940(int player, int slot);
extern int func_ov002_02281d78(int a, int b);
int func_ov002_0226cd68(int a, int b) {
    int mask;
    int i, j;
    if (data_ov002_022cf16c.requestState == 0) {
        mask = -1;
        if (b == 0x161c) {
            mask = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j <= 4; j++) {
                    if (data_ov002_022cf16c.players[i & 1].slots[j].card.id != 0 && data_ov002_022cf16c.players[i & 1].slots[j].active != 0)
                        mask |= 1 << func_ov002_021c8940(i, j);
                }
            }
        }
        if (data_ov002_022cd744[a] == 1)
            data_ov002_022cf16c.dialogResult = func_ov002_02281d78(a, b);
        else
            func_ov002_021ae5f0(0xf1, mask);
        data_ov002_022cf16c.requestState++;
        return 0;
    }
    data_ov002_022cf16c.replyValues[0] = data_ov002_022cf16c.dialogResult;
    return 1;
}
