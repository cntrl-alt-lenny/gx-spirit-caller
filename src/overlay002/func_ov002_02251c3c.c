#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int func_ov002_021c988c(int player, int kind, int extra);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02251c3c(int player, int card, int unused2) {
    unsigned i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].removedCount) {
        do {
            int id = data_ov002_022cf16c.players[player & 1].removed[i].id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetType(id) == Card_GetType(card) &&
                func_ov002_021c988c(player, 15, i) != 0)
                Ov002_AddToCardList(player, 15, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].removedCount);
    }
}
