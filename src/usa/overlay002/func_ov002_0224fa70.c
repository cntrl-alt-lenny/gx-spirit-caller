#include "../game/ov002_duel.h"

extern int Card_IsElementalHero(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int func_ov002_0223c63c(int player, int kind, int idx);
extern int func_ov002_0223c828(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224fa70(int player, int unused, int mode)
{
    if (mode == 0) {
        u32 i = 0;
        if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].extra;
            do {
                int id = row->id;
                if (Card_IsElementalHero(id) != 0 && func_ov002_021ca310(player, id) != 0 && func_ov002_0223c828(player, id) != 0) {
                    Ov002_AddToCardList(player, 12, i);
                }
                i++;
                row++;
            } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (func_ov002_0223c63c(player, k, 0) != 0)
                Ov002_AddToCardList(player, k, 0);
        }
        if (Ov002_CanRemoveFromGrave(player, player) != 0) {
            u32 j = 0;
            if (j < data_ov002_022cf08c.players[player & 1].graveCount) {
                do {
                    if (func_ov002_0223c63c(player, 14, j) != 0)
                        Ov002_AddToCardList(player, 14, j);
                    j++;
                } while (j < data_ov002_022cf08c.players[player & 1].graveCount);
            }
        }
    }
}
