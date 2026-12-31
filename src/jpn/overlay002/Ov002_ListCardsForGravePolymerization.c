#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"

extern int Card_HasSameName(int first, int second);
void Ov002_ListCardsForGravePolymerization(int player, int unused1, int unused2)
{
    u32 side = player & 1;
    u32 i = 0;
    if (gOv002_Duel.players[side].graveCount > i) {
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].grave;
        do {
            if (Card_HasSameName(row->id, POLYMERIZATION)) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
