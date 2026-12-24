#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForSkullLair(int player, int unused1, int unused2) {
    unsigned int idx = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= idx) return;
    do {
        if (Card_IsMonster(data_ov002_022cf08c.players[player & 1].grave[idx].id) != 0) {
            Ov002_AddToCardList(player, 14, idx);
        }
        idx++;
    } while (idx < data_ov002_022cf08c.players[player & 1].graveCount);
}
