#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGraveBeasts(int player, int unused1, int unused2) {
    unsigned int i;
    Ov002CardWord *c;

    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= i)
        return;
    c = gOv002_Duel.players[player & 1].grave;
    do {
        if (Card_GetType(c->id) == 0xb)
            Ov002_AddToCardList(player, GRAVE, i);
        i++;
        c++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
