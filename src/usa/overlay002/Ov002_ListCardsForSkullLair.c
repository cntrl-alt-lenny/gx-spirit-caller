#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

void Ov002_ListCardsForSkullLair(int player, int unused1, int unused2) {
    unsigned int idx = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= idx) {
        return;
    }
    do {
        if (Card_IsMonster(gOv002_Duel.players[player & 1].grave[idx].id) != 0) {
            Ov002_AddToCardList(player, GRAVE, idx);
        }
        idx++;
    } while (idx < gOv002_Duel.players[player & 1].graveCount);
}
