#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsArchfiend(int id);

void Ov002_ListCardsForArchfiendsRoar(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].graveCount <= i) {
        return;
    }
    slot = gOv002_Duel.players[player & 1].grave;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0 &&
            Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
