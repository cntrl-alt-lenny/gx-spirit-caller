#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021b9dec(int a0, int a1);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022558b0(int id)
{
    int i, player, j, k;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021babc8(player, j, id) != 0) {
                for (k = 0; k < 5; k++) {
                    if (k != j && id == func_ov002_021b9dec(player, k) && data_ov002_022cf08c.players[player & 1].slots[k].active != 0) {
                        u32 f = data_ov002_022cf08c.players[player & 1].slots[k].flags;
                        if ((((f >> 1) | (f >> 2)) & 1) == 0) {
                            if (data_ov002_022cf08c.players[player & 1].slots[j].serial > data_ov002_022cf08c.players[player & 1].slots[k].serial) {
                                func_ov002_021de390(player, j, 0, 0);
                                return 1;
                            } else {
                                func_ov002_021de390(player, k, 0, 0);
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
