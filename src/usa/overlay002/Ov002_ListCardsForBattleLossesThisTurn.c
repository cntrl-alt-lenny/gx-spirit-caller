#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

/* Lists the monsters in the Graveyard that were destroyed by battle this turn. */
void Ov002_ListCardsForBattleLossesThisTurn(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            if (DUEL.players[player & 1].grave[i].battleDestructionMark) {
                if (!DUEL.players[player & 1].grave[i].fromEarlierTurn) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
        }
    }
}
