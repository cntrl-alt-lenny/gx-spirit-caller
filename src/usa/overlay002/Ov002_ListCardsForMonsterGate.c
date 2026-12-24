#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int id);
extern void Ov002_AddToCardList(int player, int kind, int index);

void Ov002_ListCardsForMonsterGate(int player, int unused1, int unused2) {
    unsigned int i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && !Card_IsSpecialSummonOnly(id))
                Ov002_AddToCardList(player, 0xd, i);
        } while (++i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
