#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"

/*
 * Ov002_GetSpellImmunityMask  Spell immunity mask.
 * Ov002_SendDeckTopToGrave  From the top of the deck.
 */

#define IGNORE_OPPOSING_SPELLS 0x2
#define TOLL_COST 500

/* Replaying the attack must not charge either cost a second time. */
int Ov002_PaySpellAttackCosts(int player) {
    int opponent = BATTLE.other;
    int immunity = Ov002_GetSpellImmunityMask(player, BATTLE.slot);

    if (BATTLE.fieldCostHandled != 0) {
        return 1;
    }
    BATTLE.fieldCostHandled = 1;

    if ((immunity & IGNORE_OPPOSING_SPELLS) <= 0) {
        int copies = Ov002_CountActiveCardsOf(opponent, GRAVEKEEPERS_SERVANT, -1);

        if (copies > 0) {
            Ov002_QueueShowActiveCardEffects(opponent, GRAVEKEEPERS_SERVANT);
            Ov002_SendDeckTopToGrave(player, copies, 1);
        }
    }

    {
        int i;
        int copies = Ov002_CountActiveCardsExceptSides(TOLL, player, immunity);

        if (copies > 0) {
            Ov002_QueueShowActiveCardEffects(-1, TOLL);
            for (i = 0; i < copies; i++) {
                Ov002_QueueLoseLifePointsAsCost(player, TOLL_COST);
            }
        }
    }
    return 1;
}
