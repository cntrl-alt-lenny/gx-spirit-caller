#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForOtherGraveSkullServants(int player, int unused, int category) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf08c.players[side].graveCount;
    if (i < count) {
        Ov002CardWord *row;
        row = data_ov002_022cf08c.players[side].grave;
        do {
            if ((row->id == 0xfbe || row->id == 0x18c5) &&
                category != row->index * 2 + row->player) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf08c.players[side].graveCount);
    }
}
