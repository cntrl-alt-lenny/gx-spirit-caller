#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/card_text.h"

extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForMiraculousDescent(int player, int unused1, int unused2) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < gOv002_Duel.players[player & 1].removedCount) {
        p = gOv002_Duel.players[player & 1].removed;
        do {
            int id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetType(id) == 17 &&
                Ov002_CanSpecialSummonFromRemoved(player, player, i) != 0 &&
                Ov002_IsCardVisible(player, REMOVED, i) != 0) {
                Ov002_AddToCardList(player, REMOVED, i);
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[player & 1].removedCount);
    }
}
