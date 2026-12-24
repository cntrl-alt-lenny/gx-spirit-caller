#include "game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224ee48(int player, int unused1, int unused2) {
    unsigned int idx = 0;
    int side = player & 1;
    if (data_ov002_022cf16c.players[side].graveCount > idx) {
        do {
            Ov002_AddToCardList(player, 14, idx);
            idx++;
        } while (idx < data_ov002_022cf16c.players[side].graveCount);
    }
}
