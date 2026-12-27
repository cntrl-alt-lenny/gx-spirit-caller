#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForFairyOfTheSpring(int player, int unused1, int unused2) {
    unsigned int i = 0;

    if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
        do {
            if (Card_GetIcon(data_ov002_022cf08c.players[player & 1].grave[i].id) == 3) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
