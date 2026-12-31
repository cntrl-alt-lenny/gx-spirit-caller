#include "../game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);
void Ov002_ListCardsForThePuppetMagicOfDarkRuler(int player, int unused1, int unused2) {
    int flags[13];
    int n, i, k;
    unsigned j;
    n = 0;
    for (i = 1; i <= 12; i++) {
        flags[i] = 0;
    }
    for (i = 0; i <= 4; i++) {
        if (gOv002_Duel.players[player & 1].slots[i].card.id != 0) {
            gOv002_Chain.extraTargets[(gOv002_Chain.nextExtraTarget + n) & 0x7f] =
                    Ov002_GetSlotLevel(player, i);
            n++;
        }
    }
    j = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= j) {
        return;
    }
    do {
        int id = gOv002_Duel.players[player & 1].grave[j].id;
        k = Card_GetLevel(id);
        if (Card_GetType(id) == 3 && Ov002_CanSpecialSummonFromGrave(player, player, j) != 0) {
            if (flags[k] || Ov002_CanMakeCardListLevelSum(n - 1, k)) {
                flags[k] = 1;
                Ov002_AddToCardList(player, GRAVE, j);
            }
        }
        j++;
    } while (j < gOv002_Duel.players[player & 1].graveCount);
}
