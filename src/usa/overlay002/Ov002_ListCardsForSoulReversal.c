#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_GetFlipKind(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForSoulReversal(int player, int unused1, int unused2) {
    int i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
        do {
            if (Card_GetFlipKind(data_ov002_022cf08c.players[player & 1].grave[i].id) == 1)
                Ov002_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
