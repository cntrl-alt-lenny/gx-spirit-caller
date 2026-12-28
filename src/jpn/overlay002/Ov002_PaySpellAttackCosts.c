#include "../game/ov002_battle.h"
#include "game/card_ids.h"

#define IGNORE_OPPOSING_SPELLS 0x2
#define TOLL_COST 500

extern int Ov002_GetSpellImmunityMask(int player, int slot); /* Spell immunity mask. */
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_SendDeckTopToGrave(int player, int count, int mode); /* From the top of the deck. */
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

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
