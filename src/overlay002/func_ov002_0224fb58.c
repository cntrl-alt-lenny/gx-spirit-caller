#include "game/ov002_duel.h"

extern int func_0202eac8(int id);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_021ca698(int arg0, int arg1);
extern int func_ov002_0223c72c(int player, int kind, int idx);
extern int func_ov002_0223c918(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224fb58(int player, int unused, int mode)
{
    if (mode == 0) {
        u32 i = 0;
        if (i < data_ov002_022cf16c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].extra;
            do {
                int id = row->id;
                if (func_0202eac8(id) != 0 && func_ov002_021ca3f0(player, id) != 0 && func_ov002_0223c918(player, id) != 0) {
                    func_ov002_02253458(player, 12, i);
                }
                i++;
                row++;
            } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (func_ov002_0223c72c(player, k, 0) != 0)
                func_ov002_02253458(player, k, 0);
        }
        if (func_ov002_021ca698(player, player) != 0) {
            u32 j = 0;
            if (j < data_ov002_022cf16c.players[player & 1].graveCount) {
                do {
                    if (func_ov002_0223c72c(player, 14, j) != 0)
                        func_ov002_02253458(player, 14, j);
                    j++;
                } while (j < data_ov002_022cf16c.players[player & 1].graveCount);
            }
        }
    }
}
