#include "game/ov002_ai_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"

void Ov002_ListCardsForOtherGraveSkullServants(int player, int unused, int category) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[side].graveCount;
    if (i < count) {
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].grave;
        do {
            if ((row->id == SKULL_SERVANT || row->id == KING_OF_THE_SKULL_SERVANTS) &&
                category != row->index * 2 + row->player) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
