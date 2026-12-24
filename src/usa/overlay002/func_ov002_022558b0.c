#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_GetSlotCardId(int a0, int a1);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022558b0(int id)
{
    int i, player, j, k;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(player, j, id) != 0) {
                for (k = 0; k < 5; k++) {
                    if (k != j && id == Ov002_GetSlotCardId(player, k) && data_ov002_022cf08c.players[player & 1].slots[k].active != 0) {
                        u32 f = data_ov002_022cf08c.players[player & 1].slots[k].flags;
                        if ((((f >> 1) | (f >> 2)) & 1) == 0) {
                            if (data_ov002_022cf08c.players[player & 1].slots[j].serial > data_ov002_022cf08c.players[player & 1].slots[k].serial) {
                                Ov002_DestroySlotByCardId(player, j, 0, 0);
                                return 1;
                            } else {
                                Ov002_DestroySlotByCardId(player, k, 0, 0);
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
