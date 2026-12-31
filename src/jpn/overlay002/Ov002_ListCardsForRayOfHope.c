#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

void Ov002_ListCardsForRayOfHope(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *p;
    int side = player & 1;
    if (gOv002_Duel.players[side].graveCount > i) {
        p = gOv002_Duel.players[side].grave;
        do {
            int id = p->id;
            if (Card_IsMonster(id) != 0 && Ov002_CardHasAttribute(id, 1) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
