#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

void Ov002_ListCardsForBeckoningLight(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv002_Duel.players[side].graveCount;
    if (count > idx) {
        int id;
        Ov002CardWord *row = gOv002_Duel.players[side].grave;
        Ov002Player *base = &gOv002_Duel.players[side];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 && Ov002_CardHasAttribute(id, 1) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
