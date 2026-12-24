#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_02249180(int player, int unused1, int unused2) {
    int j;
    int i;
    int side;
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < data_ov002_022cf08c.players[side & 1].graveCount; j++) {
            if (Card_IsMonster(data_ov002_022cf08c.players[side & 1].grave[j].id)
                && func_ov002_021c3304(player, side, j)) {
                Ov002_AddToCardList(side, 0xe, j);
            }
        }
    }
}
