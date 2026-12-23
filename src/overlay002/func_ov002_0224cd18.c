#include "game/ov002_duel.h"

extern u32 func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224cd18(int player)
{
    u32 i = 0;
    Ov002CardWord *card;

    if (i >= data_ov002_022cf16c.players[player & 1].deckCount) {
        return;
    }
    card = data_ov002_022cf16c.players[player & 1].deck;
    do {
        if (func_0202b8c0(card->id) == 3) {
            func_ov002_02253458(player, 13, i);
        }
        i++;
        card++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
