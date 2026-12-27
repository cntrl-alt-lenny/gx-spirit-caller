#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGraveStatusTwo(int player, int unused1, int unused2) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            if (data_ov002_022cf08c.players[player & 1].grave[i].unk15 == 2)
                Ov002_AddToCardList(player, GRAVE, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
